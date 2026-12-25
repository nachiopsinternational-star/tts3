#ifndef FST_FRONTEND_HPP
#define FST_FRONTEND_HPP

#include <cstdint>
#include <cstddef>
#include <string_view>
#include <array>

namespace tts::fst {

struct PhonemeToken {
    char phoneme[16];
    uint8_t stress; // 0 = none, 1 = primary (ˈ), 2 = secondary (ˌ)
    uint8_t type;   // 0 = consonant, 1 = vowel, 2 = pause, 3 = special
};

class FstFrontend {
public:
    FstFrontend() noexcept;
    ~FstFrontend() noexcept = default;

    // Load binary FST pack (.bin) from read-only memory buffer
    bool load_pack(const uint8_t* data, size_t size) noexcept;

    // Pre-tokenize text (numbers, currency ₹, math, punctuation) and execute FST longest-match
    // Zero heap allocations: writes directly to pre-allocated static token buffer.
    // Returns number of tokens written.
    size_t synthesize(std::string_view text, PhonemeToken* out_tokens, size_t max_tokens) noexcept;

    // Number/currency expansion helper
    size_t expand_number(int64_t val, PhonemeToken* out_tokens, size_t max_tokens) noexcept;

    bool is_loaded() const noexcept { return loaded_; }

private:
    const uint8_t* bin_data_;
    size_t bin_size_;
    bool loaded_;

    // Internal CSR state pointers derived from bin_data_
    const uint32_t* index_ptr_;
    const uint32_t* edges_ptr_;
    const uint32_t* outputs_ptr_;
};

} // namespace tts::fst

#endif // FST_FRONTEND_HPP
