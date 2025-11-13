#pragma once

#include <cstddef>

#include "LWFMT/Internal/OutStream.h"
#include "LWFMT/Internal/FormatInt.h"

namespace LWFMT::detail
{

inline constexpr void WritePointer(detail::OutStream &outStream, const void *arg)
{
	WriteInt_Radix<uintptr_t, 16>(outStream, reinterpret_cast<uintptr_t>(arg));
}

inline constexpr bool FormatPointer(detail::OutStream &outStream, detail::InStream &inStream, const void *arg)
{
	detail::InStream inStreamCopy = inStream;

	char ch1;
	if (!inStreamCopy.TryPop(ch1) || ch1 != 'p')
		return false;

	WritePointer(outStream, arg);
	
	inStream = inStreamCopy;
	return true;
}

}
