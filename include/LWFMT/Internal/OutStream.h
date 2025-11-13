#pragma once

#include <cstddef>

namespace LWFMT::detail
{

struct OutStream
{
	constexpr OutStream(char *buf, size_t bufSize)
		: m_buf(buf), m_bufE(buf + bufSize - 1), m_pos(buf)
	{
	}

	constexpr bool CheckSpace(size_t n) const
	{
		return (m_pos + n) <= m_bufE;
	}

	constexpr bool TryWrite(char ch)
	{
		if (m_pos >= m_bufE) return false;
		*m_pos++ = ch;
		return true;
	}

	constexpr size_t TerminateAndGetSize()
	{
		*m_pos = '\0';
		return static_cast<size_t>(m_pos - m_buf);
	}

private:
	char *m_buf;
	char *m_bufE;
	char *m_pos;
};

}
