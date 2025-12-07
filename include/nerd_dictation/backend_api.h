/**
 * nerd-dictation Backend C API
 *
 * Portable interface for ASR backends.
 * Independent of C++ ABI - compatible across compilers.
 */

#ifndef NERD_DICTATION_BACKEND_API_H
#define NERD_DICTATION_BACKEND_API_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Opaque handle for backend */
typedef struct nerd_dictation_backend* nerd_dictation_t;

/**
 * Backend information (versioned structure)
 */
struct nerd_dictation_info {
    uint32_t struct_size;       /* sizeof(struct nerd_dictation_info) for versioning */
    const char* name;           /* Backend name (e.g. "t-one", "vosk") */
    int streaming;              /* 1 if supports streaming, 0 otherwise */
    int sample_rate;            /* Expected sample rate (Hz) */
    int channels;               /* Number of channels (usually 1) */
    int bits_per_sample;        /* Bits per sample (usually 16) */
};

/**
 * Recognition result
 */
struct nerd_dictation_result {
    const char* text;           /* Recognized text (NULL-terminated, owned by backend) */
    int is_final;               /* 1 if final result, 0 if partial */
    float confidence;           /* Confidence [0..1], -1 if not available */
};

/**
 * Callback for receiving recognition results
 * @param result Pointer to result (valid only during the call)
 * @param user_data User data passed to nerd_dictation_transcribe_stream
 */
typedef void (*nerd_dictation_result_callback)(
    const struct nerd_dictation_result* result,
    void* user_data
);

/**
 * Callback for receiving audio data
 * @param samples Buffer to fill (int16_t, mono)
 * @param max_samples Maximum number of samples to write
 * @param user_data User data
 * @return Number of samples written, 0 if stream ended, <0 on error
 */
typedef int (*nerd_dictation_audio_callback)(
    int16_t* samples,
    size_t max_samples,
    void* user_data
);

/* ============================================================================
 * Lifecycle functions
 * ============================================================================ */

/**
 * Create a backend instance
 * @return Handle or NULL on error
 *
 * NOTE: This function must be implemented by each backend
 * with the name nerd_dictation_create (exported from .so)
 */
nerd_dictation_t nerd_dictation_create(void);

/**
 * Destroy a backend instance
 * @param backend Handle obtained from nerd_dictation_create
 */
void nerd_dictation_destroy(nerd_dictation_t backend);

/**
 * Get backend information
 * @param backend Backend handle
 * @param info Pointer to structure to fill (caller must set struct_size)
 * @return 0 on success, <0 on error
 */
int nerd_dictation_get_info(nerd_dictation_t backend, struct nerd_dictation_info* info);

/* ============================================================================
 * Recognition functions
 * ============================================================================ */

/**
 * Feed audio data for recognition
 * @param backend Backend handle
 * @param samples Pointer to audio data (int16_t, mono)
 * @param num_samples Number of samples
 * @return 0 on success, <0 on error
 */
int nerd_dictation_feed(nerd_dictation_t backend, const int16_t* samples, size_t num_samples);

/**
 * Get current recognition result
 * @param backend Backend handle
 * @param result Pointer to result structure to fill
 * @return 0 on success (even if text is empty), <0 on error
 *
 * Text in result->text is valid until the next call to nerd_dictation_feed,
 * nerd_dictation_result, nerd_dictation_finalize, or nerd_dictation_reset
 */
int nerd_dictation_result(nerd_dictation_t backend, struct nerd_dictation_result* result);

/**
 * Signal end of audio stream and get final result
 * @param backend Backend handle
 * @param result Pointer to result structure to fill
 * @return 0 on success, <0 on error
 */
int nerd_dictation_finalize(nerd_dictation_t backend, struct nerd_dictation_result* result);

/**
 * Reset recognizer state for a new session
 * @param backend Backend handle
 * @return 0 on success, <0 on error
 */
int nerd_dictation_reset(nerd_dictation_t backend);

/* ============================================================================
 * Streaming API (optional, convenience wrapper)
 * ============================================================================ */

/**
 * Stream recognition with callbacks
 * @param backend Backend handle
 * @param audio_cb Callback for getting audio (called until it returns 0 or <0)
 * @param result_cb Callback for results (called on each new result)
 * @param user_data User data for callbacks
 * @return 0 on success, <0 on error
 */
int nerd_dictation_transcribe_stream(
    nerd_dictation_t backend,
    nerd_dictation_audio_callback audio_cb,
    nerd_dictation_result_callback result_cb,
    void* user_data
);

/* ============================================================================
 * Utilities
 * ============================================================================ */

/**
 * Get the last error string
 * @param backend Backend handle (can be NULL for global errors)
 * @return Error string or NULL if no errors
 */
const char* nerd_dictation_get_error(nerd_dictation_t backend);

/**
 * Get API version
 * @return Version in format MAJOR*10000 + MINOR*100 + PATCH
 */
int nerd_dictation_api_version(void);

#define NERD_DICTATION_API_VERSION 10000  /* 1.0.0 */

#ifdef __cplusplus
}
#endif

#endif /* NERD_DICTATION_BACKEND_API_H */
