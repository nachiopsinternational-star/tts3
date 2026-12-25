#include "fst_frontend_node.hpp"

Napi::FunctionReference FstFrontendNode::constructor;

Napi::Object FstFrontendNode::Init(Napi::Env env, Napi::Object exports) {
  Napi::Function func = DefineClass(env, "FstFrontendNode", {
    InstanceMethod("processText", &FstFrontendNode::ProcessText)
  });

  constructor = Napi::Persistent(func);
  constructor.SuppressDestruct();

  exports.Set("FstFrontendNode", func);
  return exports;
}

FstFrontendNode::FstFrontendNode(const Napi::CallbackInfo& info) : Napi::ObjectWrap<FstFrontendNode>(info) {
  Napi::Env env = info.Env();
  if (info.Length() < 1 || !info[0].IsString()) {
    Napi::TypeError::New(env, "String expected").ThrowAsJavaScriptException();
    return;
  }

  std::string lang = info[0].As<Napi::String>().Utf8Value();
  fstFrontend = FstFrontend(lang);
}

Napi::Value FstFrontendNode::ProcessText(const Napi::CallbackInfo& info) {
  Napi::Env env = info.Env();
  if (info.Length() < 1 || !info[0].IsString()) {
    Napi::TypeError::New(env, "String expected").ThrowAsJavaScriptException();
    return env.Null();
  }

  std::string text = info[0].As<Napi::String>().Utf8Value();
  std::vector<PhonemeToken> tokens = fstFrontend.processText(text);

  Napi::Array result = Napi::Array::New(env, tokens.size());
  for (size_t i = 0; i < tokens.size(); ++i) {
    Napi::Object token = Napi::Object::New(env);
    token.Set("phoneme", Napi::String::New(env, tokens[i].phoneme));
    token.Set("stress", Napi::Number::New(env, tokens[i].stress));
    result.Set(i, token);
  }

  return result;
}

NODE_API_MODULE(fst_frontend_node, FstFrontendNode::Init)
