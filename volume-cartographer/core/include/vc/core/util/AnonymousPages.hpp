#pragma once

// Anonymous, lazily committed pages on POSIX and Windows.

#include <cstddef>

namespace vc::pages {

// Current process id (getpid / _getpid).
int pid();

// Zero-initialised anonymous pages (MAP_ANONYMOUS / VirtualAlloc). Pages only
// become resident on first touch. Throws std::bad_alloc on failure.
void* anonAlloc(std::size_t bytes);
// The same address space, but on Windows its pages may be neither read nor
// written before anonCommit() covers them, so a large region that stays mostly
// empty is not charged against the system's commit limit. On POSIX untouched
// pages cost nothing anyway: they read as zero, and anonCommit() does nothing.
void* anonReserve(std::size_t bytes);
void anonCommit(void* ptr, std::size_t bytes);
void anonFree(void* ptr, std::size_t bytes) noexcept;

}  // namespace vc::pages
