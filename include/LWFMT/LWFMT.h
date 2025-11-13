#pragma once

#include <cstddef>

#include "LWFMT/Internal/InStream.h"
#include "LWFMT/Internal/OutStream.h"
#include "LWFMT/Internal/Parse.h"

namespace LWFMT
{

// Main entry point for formatting strings
template <typename... Args>
inline constexpr size_t Format(char *buf, size_t bufSize, const char *fmt, const Args&... args)
{
	detail::InStream inStream(fmt);
	detail::OutStream outStream(buf, bufSize);
	detail::Parse(outStream, inStream, args...);
	return outStream.TerminateAndGetSize();
}

template <size_t N, typename... Args>
inline constexpr size_t Format(char (&buf)[N], const char *fmt, const Args&... args)
{
	return Format(buf, N, fmt, args...);
}

}
