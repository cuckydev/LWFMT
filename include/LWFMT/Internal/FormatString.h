#pragma once

#include <cstddef>

#include "LWFMT/Internal/InStream.h"
#include "LWFMT/Internal/OutStream.h"

namespace LWFMT::detail
{

template <>
inline constexpr void FormatArg<const char*>(detail::OutStream &outStream, detail::InStream &inStream, const char* const &arg)
{
	char ch1;
	if (inStream.TryPeek(ch1) && ch1 != 's')
	{
		// Treat as generic pointer if not 's' specifier
		FormatArg(outStream, inStream, static_cast<const void*>(arg));
		return;
	}
	inStream.Skip();
	
	// Copy string argument
	for (const char *p = arg; *p != '\0'; p++)
		if (!outStream.TryWrite(*p)) return;
}

template <size_t N>
inline constexpr void FormatArg(detail::OutStream &outStream, detail::InStream &inStream, const char (&arg)[N])
{
	FormatArg<const char*>(outStream, inStream, arg);
}

}
