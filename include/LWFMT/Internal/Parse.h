#pragma once

#include <cstddef>

#include "LWFMT/Internal/InStream.h"
#include "LWFMT/Internal/OutStream.h"
#include "LWFMT/Internal/FormatArg.h"

namespace LWFMT::detail
{

// Parses the format string, copying characters and handling format specifiers
inline constexpr void Parse(detail::OutStream &outStream, detail::InStream &inStream)
{
	char ch1;
	while (inStream.TryPop(ch1))
	{
		if (ch1 == '%')
		{
			char ch2;
			if (inStream.TryPeek(ch2) && ch2 == '%')
			{
				// Escaped '%'
				if (!outStream.TryWrite('%')) return;
				inStream.Skip();
				continue;
			}
		}

		// Regular character
		if (!outStream.TryWrite(ch1)) return;
	}
}

template <typename T, typename... Args>
inline constexpr void Parse(detail::OutStream &outStream, detail::InStream &inStream, const T &arg, const Args&... args)
{
	char ch1;
	while (inStream.TryPop(ch1))
	{
		if (ch1 == '%')
		{
			char ch2;
			if (inStream.TryPeek(ch2) && ch2 == '%')
			{
				// Escaped '%'
				if (!outStream.TryWrite('%')) return;
				inStream.Skip();
				continue;
			}

			// Format specifier found
			if (!FormatArg(outStream, inStream, arg))
				return;
			Parse(outStream, inStream, args...);
			return;
		}

		// Regular character
		if (!outStream.TryWrite(ch1)) return;
	}
}

}
