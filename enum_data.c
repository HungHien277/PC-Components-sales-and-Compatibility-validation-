#include "struct.h"

#define X(id, label) { id, label },
const EnumOption componentTypeOptions[] = {
    COMPONENT_TYPE_LIST
};
#undef X

const int componentTypeOptionsCount = sizeof(componentTypeOptions) / sizeof(componentTypeOptions[0]);

#define X(id, label) { id, label },
const EnumOption socketTypeOptions[] = {
    SOCKET_TYPE_LIST
};
#undef X

const int socketTypeOptionsCount = sizeof(socketTypeOptions) / sizeof(socketTypeOptions[0]);

#define X(id, label) { id, label },
const EnumOption ramTypeOptions[] = {
    RAM_TYPE_LIST
};
#undef X

const int ramTypeOptionsCount = sizeof(ramTypeOptions) / sizeof(ramTypeOptions[0]);

#define X(id, label) { id, label },
const EnumOption formFactorOptions[] = {
    FORM_FACTOR_LIST
};
#undef X

const int formFactorOptionsCount = sizeof(formFactorOptions) / sizeof(formFactorOptions[0]);

#define X(id, label) { id, label },
const EnumOption pcieGenerationOptions[] = {
    PCIE_GENERATION_LIST
};
#undef X

const int pcieGenerationOptionsCount = sizeof(pcieGenerationOptions) / sizeof(pcieGenerationOptions[0]);


#define X(id, label) { id, label },
const EnumOption interfaceOptions[] = {
    STORAGE_INTERFACE_LIST
};
#undef X

const int interfaceOptionsCount = sizeof(interfaceOptions) / sizeof(interfaceOptions[0]);

#define X(id, label) { id, label },
const EnumOption efficiencyRatingOptions[] = {
    EFFICIENCY_RATING_LIST
};
#undef X

const int efficiencyRatingOptionsCount = sizeof(efficiencyRatingOptions) / sizeof(efficiencyRatingOptions[0]);

#define X(id, label) { id, label },
const EnumOption psuModularityOptions[] = {
    PSU_MODULARITY_LIST
};
#undef X

const int psuModularityOptionsCount = sizeof(psuModularityOptions) / sizeof(psuModularityOptions[0]);