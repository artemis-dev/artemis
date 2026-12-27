#include "THitCluster.h"


ClassImp(art::THitCluster)

using art::THitCluster;

THitCluster::THitCluster()
   : TTimingChargeData()
{
}

THitCluster::~THitCluster()
{
}

void THitCluster::Clear(Option_t* opt)
{
   TTimingChargeData::Clear(opt);
   fHits.clear();
}

void THitCluster::Compute() {

    std::vector<TTimingChargeData>::iterator it = fHits.begin();
    const std::vector<TTimingChargeData>::iterator itend = fHits.end();
    fCharge = 0;
    fTiming = it->GetTiming();
    
    while (it != itend) {
        fCharge += it->GetCharge();
        ++it;
    }
}