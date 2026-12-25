#include "fst_frontend_wasm.hpp"

static FstFrontend fstFrontend;

#ifdef __cplusplus
extern "C" {
#endif

void initFstFrontend(const char* lang) {
  fstFrontend = FstFrontend(lang);
}

std::vector<PhonemeToken> processText(const char* text) {
  return fstFrontend.processText(text);
}

#ifdef __cplusplus
}
#endif
