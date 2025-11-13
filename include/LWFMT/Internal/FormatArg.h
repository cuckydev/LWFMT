#pragma once

#include <cstddef>

#include "LWFMT/Internal/InStream.h"
#include "LWFMT/Internal/OutStream.h"
#include "LWFMT/Internal/FormatArg.h"

// Formatters that don't specialize the FormatArg function must be before the default template so it can call them
#include "LWFMT/Internal/FormatInt.h"
#include "LWFMT/Internal/FormatPointer.h"

namespace LWFMT::detail
{

template <typename T>
inline constexpr void FormatArg(detail::OutStream &outStream, detail::InStream &inStream, const T &arg)
{
	if constexpr (std::is_integral_v<T>)
	{
		FormatInt(outStream, inStream, arg);
	}
	else if constexpr (std::is_pointer_v<T>)
	{
		inStream.Skip(); // Skip 'p'
		FormatInt_Radix<uintptr_t, 16>(outStream, reinterpret_cast<uintptr_t>(arg));
	}
#ifdef LWFMT_HAS_FLOAT
	else if constexpr (std::is_floating_point_v<T>)
	{
		// TODO: Not needed for current targets, so not implemented yet
		static_assert(false, "LWFMT floating point formatting not implemented");
	}
#endif
	else
	{
		// Unsupported type, do nothing
		static_assert(false, "Unsupported LWFMT argument type");
	}
}

}

// Formatters that specialize the FormatArg function must be after the default template
#include "LWFMT/Internal/FormatString.h"
