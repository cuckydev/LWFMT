#pragma once

#include <cstddef>

namespace LWFMT::detail
{

struct InStream
{
	constexpr InStream(const char *buf)
		: m_buf(buf), m_pos(0)
	{
	}

	constexpr InStream(const InStream &other)
		: m_buf(other.m_buf), m_pos(other.m_pos)
	{
	}
	InStream &operator=(const InStream &other)
	{
		m_buf = other.m_buf;
		m_pos = other.m_pos;
		return *this;
	}

	constexpr bool TryPop(char &ch)
	{
		if (m_buf[m_pos] == '\0') return false;
		ch = m_buf[m_pos++];
		return true;
	}

	constexpr bool TryPeek(char &ch) const
	{
		if (m_buf[m_pos] == '\0') return false;
		ch = m_buf[m_pos];
		return true;
	}

	constexpr void Skip()
	{
		if (m_buf[m_pos] != '\0') m_pos++;
	}

private:
	const char *m_buf;
	size_t m_pos;
};

}
