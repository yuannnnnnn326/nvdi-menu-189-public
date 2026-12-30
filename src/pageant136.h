#pragma once
// Pure candidate gate shared by the native adapter and its portable boundary tests.
// Native live-list membership and NRAS_PLAIN_COMMONER are independently verified
// before calling this function; read NPC-to-ruler affection using the roster getter.
static inline int pageant136CoreEligible(int canonical_live, int plain_commoner,
                                         int age, int sex, int has_love,
                                         int npc_love) {
    return canonical_live && plain_commoner && age >= 18 && sex == 3 &&
           has_love && npc_love >= 70;
}
