#ifndef ZZ_TRIAL_FENCE_POLICY_H
#define ZZ_TRIAL_FENCE_POLICY_H
typedef enum { ZZ_FENCE_CLEAR=0, ZZ_FENCE_OWNED=1, ZZ_FENCE_HOLD=2 } ZZFenceMode;
typedef struct {
 int listing_ok, root_present, root_readable, stable;
 int pending_present, resolved_present, pending_valid, resolved_valid, equal;
 int owned, owned_matches, sticky_fault;
} ZZFenceEvidence;
/* Pure, conservative classification. No file write or game action. */
static inline ZZFenceMode zzFenceClassify(ZZFenceEvidence e){
 if(e.sticky_fault||!e.listing_ok||!e.stable)return ZZ_FENCE_HOLD;
 if(!e.root_present)return (e.owned||e.pending_present||e.resolved_present)?ZZ_FENCE_HOLD:ZZ_FENCE_CLEAR;
 if(!e.root_readable)return ZZ_FENCE_HOLD;
 if(!e.pending_present)return (e.owned||e.resolved_present)?ZZ_FENCE_HOLD:ZZ_FENCE_CLEAR;
 if(!e.pending_valid||(e.resolved_present&&!e.resolved_valid))return ZZ_FENCE_HOLD;
 if(e.resolved_present&&e.equal)return e.owned?ZZ_FENCE_HOLD:ZZ_FENCE_CLEAR;
 if(e.owned&&e.owned_matches)return ZZ_FENCE_OWNED;
 return ZZ_FENCE_HOLD;
}
#endif
