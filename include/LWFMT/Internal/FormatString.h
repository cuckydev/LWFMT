#pragma once

#include <cstddef>

#include "LWFMT/Internal/InStream.h"
#include "LWFMT/Internal/OutStream.h"

namespace LWFMT::detail
{

template <>
inline constexpr bool FormatArg_Inner<const char*>(detail::OutStream &outStream, detail::InStream &inStream, const char* const &arg)
{
	detail::InStream inStreamCopy = inStream;

	char ch1;
	if (inStreamCopy.TryPop(ch1) && ch1 != 's')
	{
		// Treat as generic pointer if not 's' specifier

		return FormatArg(outStream, inStream, static_cast<const void*>(arg));
	}

	inStream = inStreamCopy;
	
	// Copy string argument
	for (const char *p = arg; *p != '\0'; p++)
	{
		if (!outStream.TryWrite(*p))
			return false;
	}
	return true;
}

template <size_t N>
inline constexpr bool FormatArg_Inner(detail::OutStream &outStream, detail::InStream &inStream, const char (&arg)[N])
{
	return FormatArg_Inner<const char*>(outStream, inStream, arg);
}

}
