// cluster of hits contains the hit information and the cluster information


#ifndef THITCLUSTER_H
#define THITCLUSTER_H

#include "TTimingChargeData.h"
#include <vector>

namespace art {
   class THitCluster;
}



class art::THitCluster : public TTimingChargeData {

public:
   THitCluster();
   virtual ~THitCluster();

   virtual void Clear(Option_t *opt="");
   std::vector<TTimingChargeData>& GetHits() {return fHits;}

   virtual void Compute();
protected:
   std::vector<TTimingChargeData> fHits; // 

   ClassDef(THitCluster,1) // cluster of hits contains the hit information and the cluster information
};



#endif // THITCLUSTER_H