/* $Id:$ */
/**
 * @file   TMpiFileDataSource.cc
 * @date   Created : 2026-12-01 12:18:00 JST
 * @date   Last Modified : 2026-12-01 12:18:00 JST
 * @brief  Implementation of the TMpiFileDataSource class
 * @details This class implements a data source for reading from a TFile.
 * @author Shinsuke OTA <ota@rcnp.osaka-u.ac.jp>
 
 *  
 *    Copyright (C)2013
 */
#include "TMpiFileDataSource.h"

#ifdef USE_MPI
#ifdef HAVE_MPI_H
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <limits>

art::TMpiFileDataSource::TMpiFileDataSource(const char *name)
{
   fStatus = kERROR;
   if (!name || !*name) return;

   int initialized = 0;
   int finalized = 0;
   MPI_Initialized(&initialized);
   MPI_Finalized(&finalized);
   if (!initialized || finalized) return;

   // Each rank owns its file handle and can open and close it independently.
   MPI_File file = MPI_FILE_NULL;
   if (MPI_File_open(MPI_COMM_SELF, name, MPI_MODE_RDONLY, MPI_INFO_NULL, &file)
       == MPI_SUCCESS) {
      fFile = file;
      fStatus = kReady;
   }
}

art::TMpiFileDataSource::~TMpiFileDataSource()
{
   if (fFile == MPI_FILE_NULL) return;
   int finalized = 0;
   MPI_Finalized(&finalized);
   if (!finalized) MPI_File_close(&fFile);
}

Int_t art::TMpiFileDataSource::IsPrepared()
{
   return fStatus == kReady ? kTRUE : kFALSE;
}

Int_t art::TMpiFileDataSource::Read(Char_t *buf, const Int_t &size)
{
   if (size <= 0 || fStatus != kReady) return 0;

   Int_t total = 0;
   while (total < size) {
      if (fPosition < fBufferStart || fPosition - fBufferStart >= fValidBytes) {
         if (!Refill()) break;
      }

      const auto offset = static_cast<int>(fPosition - fBufferStart);
      const Int_t count = std::min(size - total, fValidBytes - offset);
      std::memcpy(buf + total, fBuffer.get() + offset, count);
      total += count;
      fPosition += count;
   }
   return total;
}

Int_t art::TMpiFileDataSource::Seek(Long_t offset, Int_t origin)
{
   if (fFile == MPI_FILE_NULL) return -1;

   MPI_Offset base = 0;
   switch (origin) {
   case SEEK_SET:
      break;
   case SEEK_CUR:
      base = fPosition;
      break;
   case SEEK_END:
      if (MPI_File_get_size(fFile, &base) != MPI_SUCCESS) {
         fStatus = kERROR;
         return -1;
      }
      break;
   default:
      return -1;
   }

   if (offset < -base || offset > std::numeric_limits<MPI_Offset>::max() - base) {
      return -1;
   }

   fPosition = base + offset;
   fStatus = kReady;
   return 0;
}

bool art::TMpiFileDataSource::Refill()
{
   if (!fBuffer) fBuffer.reset(new Char_t[kBufferSize]);

   // MPI_File_open sets a contiguous byte view, so fPosition is a byte offset.
   fValidBytes = 0;
   MPI_Status status;
   int count = 0;
   if (MPI_File_read_at(fFile, fPosition, fBuffer.get(), kBufferSize, MPI_BYTE, &status)
       != MPI_SUCCESS
       || MPI_Get_count(&status, MPI_BYTE, &count) != MPI_SUCCESS
       || count < 0 || count > kBufferSize
       || count > std::numeric_limits<MPI_Offset>::max() - fPosition) {
      fStatus = kERROR;
      return false;
   }

   fBufferStart = fPosition;
   fValidBytes = count;
   if (count == 0) {
      fStatus = kEOF;
      return false;
   }
   return true;
}
#endif // HAVE_MPI
#endif // USE_MPI