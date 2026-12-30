/* JSON decoding, native menu controls and shared character generation. */
static id v4json(NSData *d){
 if(!d||!d.length||d.length>262144)return nil;
 id (*get)(const char*)=dlsym((P)(long)-2,"objc_getClass");id cls=get?get("NSJSONSerialization"):nil;
 return cls?[cls JSONObjectWithData:d options:0 error:0]:nil;
}

#include "native_appearance_slots.inc"
#include "native_ui_helpers.inc"
#include "native_menu_controls.inc"
#include "native_candidate_generation.inc"
#include "native_unity_properties.inc"
