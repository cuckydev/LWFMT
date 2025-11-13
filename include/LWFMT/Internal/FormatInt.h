#pragma once

#include <cstddef>
#include <limits>
#include <type_traits>

#include "LWFMT/Internal/InStream.h"
#include "LWFMT/Internal/OutStream.h"

namespace LWFMT::detail
{

// Digit table
inline constexpr char DigitTable[] = "0123456789ABCDEF";

template <size_t Radix>
inline constexpr void CheckRadix()
{
	static_assert(Radix >= 2 && Radix <= (sizeof(DigitTable) / sizeof(DigitTable[0])), "Unsupported radix");
}

template <typename T, size_t Radix>
constexpr size_t GetNeededDigits()
{
	CheckRadix<Radix>();

	// Get max representable value
	// Value must be unsigned so it can fit the minimum signed value
	using U = std::make_unsigned_t<T>;
	constexpr U maxValue = std::is_signed_v<T>
		? static_cast<U>(std::numeric_limits<T>::max()) + 1
		: std::numeric_limits<T>::max();

	size_t digits = 0;
	for (U value = maxValue; value; value /= Radix)
		digits++;
	return digits;
}

template <typename T, size_t Radix>
inline constexpr void WriteInt_Radix(detail::OutStream &outStream, const T &arg)
{
	CheckRadix<Radix>();

	// Value must be unsigned so it can fit the minimum signed value
	using U = std::make_unsigned_t<T>;
	U value;

	// Handle sign for signed types
	bool negative = false;
	if constexpr (std::is_signed_v<T>)
	{
		if (arg < 0)
		{
			negative = true;
			value = static_cast<U>(-arg);
		}
		else
		{
			value = static_cast<U>(arg);
		}
	}
	else
	{
		value = arg;
	}

	// Temporary buffer for digits (max for base 2 with 64-bit = 64 chars + sign)
	char tmp[GetNeededDigits<T, 2>()];
	char *p = tmp + sizeof(tmp);
	char *e = p;

	// Convert to digits in reverse order
	do
	{
		*--p = DigitTable[value % Radix];
		value /= Radix;
	} while (value);

	if (negative)
	{
		if (!outStream.TryWrite('-'))
			return;
	}

	// Copy into output buffer if space allows
	while (p != e)
	{
		if (!outStream.TryWrite(*p++))
			return;
	}
}

template <typename T>
inline constexpr bool FormatInt(detail::OutStream &outStream, detail::InStream &inStream, const T &arg)
{
	detail::InStream inStreamCopy = inStream;

	char ch1;
	if (!inStreamCopy.TryPop(ch1))
		return false;
	
	switch (ch1)
	{
	case 'd':
		WriteInt_Radix<T, 10>(outStream, arg);
		break;
	case 'o':
		WriteInt_Radix<T, 8>(outStream, arg);
		break;
	case 'x':
		WriteInt_Radix<T, 16>(outStream, arg);
		break;
	case 'b':
		WriteInt_Radix<T, 2>(outStream, arg);
		break;
	case 'c':
		if (!outStream.TryWrite(static_cast<char>(arg)))
			return false;
		break;
	default:
		return false;
	}

	inStream = inStreamCopy;
	return true;
}

}
