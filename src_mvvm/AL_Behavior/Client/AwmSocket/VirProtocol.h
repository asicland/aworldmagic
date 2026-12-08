#pragma once

#include <QByteArray>
#include <QtGlobal>

namespace AL_Behavior
{
    namespace Client
    {
        namespace AwmSocket
        {
            namespace VirProtocol
            {
                constexpr int BufSize = 1024;
                constexpr quint64 MaxUploadBytes = 64ULL * 1024ULL * 1024ULL;

                constexpr quint32 SendPidHdr = 0xAABB0000u;
                constexpr quint32 SendPidTail = 0xCCDD0000u;

                class RequestReader
                {
                private:
                    const QByteArray& _Data;
                    qint64 _Pos = 0;

                public:
                    explicit RequestReader(const QByteArray& data)
                        : _Data(data)
                    {
                    }

                    qint64 Pos() const { return _Pos; }

                    bool AtEnd() const { return _Pos >= _Data.size(); }

                    bool ReadLine(QByteArray& out)
                    {
                        out.clear();
                        const int nl = _Data.indexOf('\n', static_cast<int>(_Pos));
                        if (nl < 0)
                            return false;

                        out = _Data.mid(static_cast<int>(_Pos), nl - static_cast<int>(_Pos));
                        if (out.endsWith('\r'))
                            out.chop(1);

                        _Pos = nl + 1;
                        return true;
                    }

                    bool ReadExact(QByteArray& out, qint64 size)
                    {
                        if (size < 0 || _Pos + size > _Data.size())
                            return false;

                        out = _Data.mid(static_cast<int>(_Pos), static_cast<int>(size));
                        _Pos += size;
                        return true;
                    }

                    bool ReadSize64(quint64& value)
                    {
                        QByteArray buf;
                        if (!ReadExact(buf, 8))
                            return false;

                        value = 0;
                        for (int i = 0; i < 8; ++i)
                            value |= (static_cast<quint64>(static_cast<unsigned char>(buf[i])) << (i * 8));
                        return true;
                    }
                };

                inline void AppendSize32(QByteArray& buf, quint32 value)
                {
                    for (int i = 0; i < 4; ++i)
                        buf.append(static_cast<char>((value >> (i * 8)) & 0xFF));
                }

                inline void AppendSize64(QByteArray& buf, quint64 value)
                {
                    for (int i = 0; i < 8; ++i)
                        buf.append(static_cast<char>((value >> (i * 8)) & 0xFF));
                }

                inline void AppendPid(QByteArray& buf, qint64 pid)
                {
                    AppendSize32(buf, SendPidHdr);
                    AppendSize32(buf, static_cast<quint32>(pid));
                    AppendSize32(buf, SendPidTail);
                }

                inline void AppendOut(QByteArray& buf, const QByteArray& payload)
                {
                    buf.append("OUT\n");
                    AppendSize64(buf, static_cast<quint64>(payload.size()));
                    if (!payload.isEmpty())
                        buf.append(payload);
                }

                inline void AppendErr(QByteArray& buf, const char* message)
                {
                    buf.append("ERR\n");
                    buf.append(message);
                    buf.append('\n');
                }

                inline void AppendOk(QByteArray& buf)
                {
                    buf.append("OK\n");
                }

                inline void AppendFileHeader(QByteArray& buf, quint64 fullFileSize)
                {
                    buf.append("FILE\n");
                    AppendSize64(buf, fullFileSize);
                }

            }; // namespace VirProtocol
        }; // namespace AwmSocket
    }; // namespace Client
}; // namespace AL_Behavior
