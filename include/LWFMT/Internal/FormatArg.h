#pragma once

#include <cstddef>

#include "LWFMT/Internal/InStream.h"
#include "LWFMT/Internal/OutStream.h"
#include "LWFMT/Internal/FormatArg.h"

// Formatters that don't specialize the FormatArg_Inner function must be before the default template so it can call them
#include "LWFMT/Internal/FormatInt.h"
#include "LWFMT/Internal/FormatPointer.h"

namespace LWFMT::detail
{

template <typename T>
inline constexpr bool FormatArg_Inner(detail::OutStream &outStream, detail::InStream &inStream, const T &arg)
{
	if constexpr (std::is_integral_v<T>)
	{
		return FormatInt(outStream, inStream, arg);
	}
	else if constexpr (std::is_pointer_v<T>)
	{
		return FormatPointer(outStream, inStream, arg);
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

template <typename T>
inline constexpr bool FormatArg(detail::OutStream &outStream, detail::InStream &inStream, const T &arg)
{
	detail::InStream inStreamCopy = inStream;
	if (!FormatArg_Inner(outStream, inStreamCopy, arg))
		return false;
	inStream = inStreamCopy;
	return true;
}

}

// Formatters that specialize the FormatArg_Inner function must be after the default template
#include "LWFMT/Internal/FormatString.h"
