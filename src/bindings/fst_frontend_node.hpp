#pragma once

#include <napi.h>
#include "../engine/fst_frontend.hpp"

class FstFrontendNode : public Napi::ObjectWrap<FstFrontendNode> {
public:
  static Napi::Object Init(Napi::Env env, Napi::Object exports);
  FstFrontendNode(const Napi::CallbackInfo& info);

private:
  static Napi::FunctionReference constructor;
  FstFrontend fstFrontend;

  Napi::Value ProcessText(const Napi::CallbackInfo& info);
};
