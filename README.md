# nerd-dictation API

Portable C API for ASR (Automatic Speech Recognition) backends.

## Overview

This repository contains the C API header for nerd-dictation backends. It provides a stable, ABI-compatible interface that can be used by:

- **Frontends** - applications that use speech recognition
- **Backends** - ASR engine implementations (Vosk, Whisper, T-one, etc.)

## Usage

### As a git submodule

```bash
git submodule add <repo-url> ThirdParty/nerd-dictation-api
```

Then in CMakeLists.txt:

```cmake
add_subdirectory(ThirdParty/nerd-dictation-api)
target_link_libraries(your_target PRIVATE nerd-dictation-api)
```

### Direct include

Simply copy `include/nerd_dictation/backend_api.h` to your project.

## API Overview

### Lifecycle

```c
nerd_dictation_t backend = nerd_dictation_create();
// ... use backend ...
nerd_dictation_destroy(backend);
```

### Recognition

```c
// Feed audio chunks
nerd_dictation_feed(backend, samples, num_samples);

// Get current result
struct nerd_dictation_result result;
nerd_dictation_result(backend, &result);
printf("Text: %s (final: %d)\n", result.text, result.is_final);

// Finalize when done
nerd_dictation_finalize(backend, &result);
```

### Streaming with callbacks

```c
int audio_callback(int16_t* buffer, size_t max_samples, void* user_data) {
    // Fill buffer with audio samples
    // Return number of samples, 0 for end, <0 for error
}

void result_callback(const struct nerd_dictation_result* result, void* user_data) {
    printf("%s: %s\n", result->is_final ? "FINAL" : "partial", result->text);
}

nerd_dictation_transcribe_stream(backend, audio_callback, result_callback, user_data);
```

## License

MIT
