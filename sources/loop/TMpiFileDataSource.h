/* $Id:$ */
/**
 * @file   TMpiFileDataSource.h
 * @date   Created : Jul 13, 2013 15:13:46 JST
 *   Last Modified : 2024-06-09 14:14:23 JST
 * @author Shinsuke OTA <ota@cns.s.u-tokyo.ac.jp>
 *  
 *  
 *    Copyright (C)2013
 */
#ifndef TMPIFILEDATASOURCE_H
#define TMPIFILEDATASOURCE_H

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#ifdef USE_MPI
#ifdef HAVE_MPI_H
#include <mpi.h>
#endif
   

#include "TDataSource.h"
#include <sys/stat.h>

namespace art{
   class TMpiFileDataSource;
}

class art::TMpiFileDataSource  : public TDataSource {

public:
   TMpiFileDataSource(const char* name);
   virtual ~TMpiFileDataSource();

  TMpiFileDataSource(const TMpiFileDataSource &) = delete;
   TMpiFileDataSource &operator=(const TMpiFileDataSource &) = delete;   

   virtual Int_t Read(Char_t *buf, const Int_t &size) override;
   virtual Int_t Seek(Long_t offset, Int_t origin) override;

   virtual Int_t IsPrepared() override;

protected:
  bool Refill();

   static constexpr int kBufferSize = 100'000'000;

   MPI_File fFile = MPI_FILE_NULL;
   std::unique_ptr<Char_t[]> fBuffer;
   MPI_Offset fPosition = 0;
   MPI_Offset fBufferStart = 0;
   int fValidBytes = 0;
};

#endif

#endif // end of #ifdef TMpiFileDataSource_H
