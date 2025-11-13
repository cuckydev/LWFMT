#pragma once

#include <cstddef>

#include "LWFMT/Internal/OutStream.h"
#include "LWFMT/Internal/FormatInt.h"

namespace LWFMT::detail
{

inline constexpr void WritePointer(detail::OutStream &outStream, void *arg)
{
	FormatInt_Radix<uintptr_t, 16>(outStream, reinterpret_cast<uintptr_t>(arg));
}

inline constexpr void FormatPointer(detail::OutStream &outStream, detail::InStream &inStream, void *arg)
{
	char ch1;
	if (!inStream.TryPeek(ch1) || ch1 != 'p')
		return;
	inStream.Skip();

	WritePointer(outStream, arg);
}

}
