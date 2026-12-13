#define _REALLY_INCLUDE_SYS__SYSTEM_PROPERTIES_H_
#include <sys/_system_properties.h>

#include <android-base/properties.h>
#include "vendor_init.h"

static void property_override(const char* prop, const char* value, bool add = true) {
    prop_info* pi = (prop_info*)__system_property_find(prop);
    if (pi != nullptr) {
        __system_property_update(pi, value, strlen(value));
    } else if (add) {
        __system_property_add(prop, strlen(prop), value, strlen(value));
    }
}

void vendor_load_properties() {
    std::string vendor_model = android::base::GetProperty("ro.product.vendor.model", "");
    if (!vendor_model.empty()) {
        property_override("ro.product.model", vendor_model.c_str());
        property_override("ro.product.system.model", vendor_model.c_str());
    }
}
