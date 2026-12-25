#pragma once

#include <vector>
#include <string>
#include "../engine/fst_frontend.hpp"

#ifdef __cplusplus
extern "C" {
#endif

void initFstFrontend(const char* lang);
std::vector<PhonemeToken> processText(const char* text);

#ifdef __cplusplus
}
#endif
