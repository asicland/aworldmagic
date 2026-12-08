#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Archive/ZipCryptoWriter.h>

namespace AL_Behavior
{
    namespace
    {
        quint32 Crc32Update(quint32 crc, quint8 byte)
        {
            static quint32 table[256];
            static bool ready = false;
            if (!ready)
            {
                for (quint32 i = 0; i < 256; ++i)
                {
                    quint32 c = i;
                    for (int k = 0; k < 8; ++k)
                    {
                        c = (c & 1u) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
                    }
                    table[i] = c;
                }
                ready = true;
            }
            return table[(crc ^ byte) & 0xffu] ^ (crc >> 8);
        }

        void DosDateTime(quint16& dosTime, quint16& dosDate)
        {
            QDateTime const now = QDateTime::currentDateTime();
            QTime const t = now.time();
            QDate const d = now.date();
            dosTime = static_cast<quint16>(
                (t.hour() << 11) | (t.minute() << 5) | (t.second() / 2));
            int const year = qMax(1980, d.year());
            dosDate = static_cast<quint16>(
                ((year - 1980) << 9) | (d.month() << 5) | d.day());
        }

        // Shared ZipCrypto keystream used by writer encrypt and reader decrypt. Added: 13.09.2026
        void ZipCryptoUpdateKeys(quint32 keys[3], quint8 byte)
        {
            keys[0] = Crc32Update(keys[0], byte);
            keys[1] = (keys[1] + (keys[0] & 0xffu)) * 134775813u + 1u;
            keys[2] = Crc32Update(keys[2], static_cast<quint8>((keys[1] >> 24) & 0xffu));
        }

        quint8 ZipCryptoStreamByte(quint32 const keys[3])
        {
            quint32 const temp = keys[2] | 2u;
            return static_cast<quint8>(((temp * (temp ^ 1u)) >> 8) & 0xffu);
        }

        void ZipCryptoInitKeys(quint32 keys[3], QByteArray const& passwordBytes)
        {
            keys[0] = 305419896u;
            keys[1] = 591751049u;
            keys[2] = 878082192u;
            for (char const ch : passwordBytes)
            {
                ZipCryptoUpdateKeys(keys, static_cast<quint8>(ch));
            }
        }
    }

    //-----
    // Function: ZipCryptoWriter::ZipCryptoWriter()
    // Date: 13.09.2026
    // Open zipPath for write; ZipCrypto keys come from the UTF-8 password.
    // Changed: 14.09.2026 — Moved to AL_Behavior::Archive with TarZip.
    //-----
    ZipCryptoWriter::ZipCryptoWriter(QString const& filePath, QString const& password)
        : _PasswordBytes(password.toUtf8())
        , _Error(false)
        , _Closed(false)
    {
        _File.setFileName(filePath);
        if (!_File.open(QIODevice::WriteOnly | QIODevice::Truncate))
        {
            _Error = true;
        }
    }

    //-----
    // Function: ZipCryptoWriter::~ZipCryptoWriter()
    // Date: 13.09.2026
    // Close() writes the central directory if the caller did not.
    //-----
    ZipCryptoWriter::~ZipCryptoWriter()
    {
        if (!_Closed)
        {
            Close();
        }
    }

    //-----
    // Function: ZipCryptoWriter::WriteU16()
    // Date: 13.09.2026
    // Little-endian uint16 into the zip file.
    //-----
    void ZipCryptoWriter::WriteU16(quint16 value)
    {
        char buf[2] = {
            static_cast<char>(value & 0xffu),
            static_cast<char>((value >> 8) & 0xffu)
        };
        if (_File.write(buf, 2) != 2)
        {
            _Error = true;
        }
    }

    //-----
    // Function: ZipCryptoWriter::WriteU32()
    // Date: 13.09.2026
    // Little-endian uint32 into the zip file.
    //-----
    void ZipCryptoWriter::WriteU32(quint32 value)
    {
        char buf[4] = {
            static_cast<char>(value & 0xffu),
            static_cast<char>((value >> 8) & 0xffu),
            static_cast<char>((value >> 16) & 0xffu),
            static_cast<char>((value >> 24) & 0xffu)
        };
        if (_File.write(buf, 4) != 4)
        {
            _Error = true;
        }
    }

    //-----
    // Function: ZipCryptoWriter::WriteBytes()
    // Date: 13.09.2026
    // Raw bytes; empty is a no-op.
    //-----
    void ZipCryptoWriter::WriteBytes(QByteArray const& bytes)
    {
        if (bytes.isEmpty())
        {
            return;
        }
        if (_File.write(bytes) != bytes.size())
        {
            _Error = true;
        }
    }

    //-----
    // Function: ZipCryptoWriter::DeflateRaw()
    // Date: 13.09.2026
    // ZIP stored compression method 8 is raw deflate (windowBits -15).
    //-----
    QByteArray ZipCryptoWriter::DeflateRaw(QByteArray const& data) const
    {
        z_stream strm{};
        if (deflateInit2(
                &strm,
                Z_DEFAULT_COMPRESSION,
                Z_DEFLATED,
                -MAX_WBITS,
                8,
                Z_DEFAULT_STRATEGY)
            != Z_OK)
        {
            return QByteArray();
        }

        uLong const bound = compressBound(static_cast<uLong>(qMax(1, data.size())));
        QByteArray out;
        out.resize(static_cast<int>(bound));
        strm.next_in = reinterpret_cast<Bytef*>(const_cast<char*>(data.constData()));
        strm.avail_in = static_cast<uInt>(data.size());
        strm.next_out = reinterpret_cast<Bytef*>(out.data());
        strm.avail_out = static_cast<uInt>(out.size());

        int const ret = deflate(&strm, Z_FINISH);
        deflateEnd(&strm);
        if (ret != Z_STREAM_END)
        {
            return QByteArray();
        }
        out.resize(static_cast<int>(strm.total_out));
        return out;
    }

    //-----
    // Function: ZipCryptoWriter::InitKeys()
    // Date: 13.09.2026
    // Traditional PKWARE ZipCrypto key schedule from the password.
    // Changed: 13.09.2026 — Shared ZipCryptoInitKeys with ZipCryptoReader.
    //-----
    void ZipCryptoWriter::InitKeys(quint32 keys[3]) const
    {
        ZipCryptoInitKeys(keys, _PasswordBytes);
    }

    //-----
    // Function: ZipCryptoWriter::UpdateKeys()
    // Date: 13.09.2026
    // Changed: 13.09.2026 — Shared ZipCryptoUpdateKeys with ZipCryptoReader.
    //-----
    void ZipCryptoWriter::UpdateKeys(quint32 keys[3], quint8 byte)
    {
        ZipCryptoUpdateKeys(keys, byte);
    }

    //-----
    // Function: ZipCryptoWriter::DecryptByte()
    // Date: 13.09.2026
    // Next ZipCrypto keystream byte (APPNOTE encrypt_byte uses the same stream).
    // Changed: 13.09.2026 — Shared ZipCryptoStreamByte with ZipCryptoReader.
    //-----
    quint8 ZipCryptoWriter::DecryptByte(quint32 const keys[3])
    {
        return ZipCryptoStreamByte(keys);
    }

    //-----
    // Function: ZipCryptoWriter::Encrypt()
    // Date: 13.09.2026
    // 12-byte encryption header (last byte = CRC high) plus encrypted deflate payload.
    //-----
    QByteArray ZipCryptoWriter::Encrypt(QByteArray const& plain, quint32 crc32) const
    {
        quint32 keys[3];
        InitKeys(keys);

        QByteArray out;
        out.resize(12 + plain.size());
        for (int i = 0; i < 11; ++i)
        {
            quint8 const rnd = static_cast<quint8>(QRandomGenerator::global()->bounded(256));
            quint8 const stream = DecryptByte(keys);
            UpdateKeys(keys, rnd);
            out[i] = static_cast<char>(stream ^ rnd);
        }
        quint8 const lastPlain = static_cast<quint8>((crc32 >> 24) & 0xffu);
        quint8 const lastStream = DecryptByte(keys);
        UpdateKeys(keys, lastPlain);
        out[11] = static_cast<char>(lastStream ^ lastPlain);

        for (int i = 0; i < plain.size(); ++i)
        {
            quint8 const p = static_cast<quint8>(plain.at(i));
            quint8 const stream = DecryptByte(keys);
            UpdateKeys(keys, p);
            out[12 + i] = static_cast<char>(stream ^ p);
        }
        return out;
    }

    //-----
    // Function: ZipCryptoWriter::AddFile()
    // Date: 13.09.2026
    // Local file header + encrypted deflate body; remember a central-directory entry.
    //-----
    void ZipCryptoWriter::AddFile(QString const& archivePath, QByteArray const& data)
    {
        if (_Error || _Closed || !_File.isOpen())
        {
            _Error = true;
            return;
        }

        QString normalized = archivePath;
        normalized.replace(QLatin1Char('\\'), QLatin1Char('/'));
        QByteArray const fileName = normalized.toUtf8();
        QByteArray const deflated = DeflateRaw(data);
        if (deflated.isEmpty() && !data.isEmpty())
        {
            _Error = true;
            return;
        }

        quint32 const crc = static_cast<quint32>(
            ::crc32(0L, reinterpret_cast<Bytef const*>(data.constData()),
                static_cast<uInt>(data.size())));
        QByteArray const encrypted = Encrypt(deflated, crc);

        quint16 dosTime = 0;
        quint16 dosDate = 0;
        DosDateTime(dosTime, dosDate);

        quint16 const flags = 0x0001u | 0x0800u;
        quint16 const method = 8;
        qint64 const localOffset = _File.pos();

        WriteU32(0x04034b50u);
        WriteU16(20);
        WriteU16(flags);
        WriteU16(method);
        WriteU16(dosTime);
        WriteU16(dosDate);
        WriteU32(crc);
        WriteU32(static_cast<quint32>(encrypted.size()));
        WriteU32(static_cast<quint32>(data.size()));
        WriteU16(static_cast<quint16>(fileName.size()));
        WriteU16(0);
        WriteBytes(fileName);
        WriteBytes(encrypted);
        if (_Error)
        {
            return;
        }

        CentralEntry entry;
        entry.fileName = fileName;
        entry.flags = flags;
        entry.method = method;
        entry.dosTime = dosTime;
        entry.dosDate = dosDate;
        entry.crc32 = crc;
        entry.compressedSize = static_cast<quint32>(encrypted.size());
        entry.uncompressedSize = static_cast<quint32>(data.size());
        entry.localHeaderOffset = static_cast<quint32>(localOffset);
        _Entries.append(entry);
    }

    //-----
    // Function: ZipCryptoWriter::Close()
    // Date: 13.09.2026
    // Central directory + EOCD. Safe to call once.
    //-----
    void ZipCryptoWriter::Close()
    {
        if (_Closed)
        {
            return;
        }
        _Closed = true;
        if (!_File.isOpen())
        {
            _Error = true;
            return;
        }
        if (_Error)
        {
            _File.close();
            return;
        }

        qint64 const cdStart = _File.pos();
        for (CentralEntry const& entry : _Entries)
        {
            WriteU32(0x02014b50u);
            WriteU16(20);
            WriteU16(20);
            WriteU16(entry.flags);
            WriteU16(entry.method);
            WriteU16(entry.dosTime);
            WriteU16(entry.dosDate);
            WriteU32(entry.crc32);
            WriteU32(entry.compressedSize);
            WriteU32(entry.uncompressedSize);
            WriteU16(static_cast<quint16>(entry.fileName.size()));
            WriteU16(0);
            WriteU16(0);
            WriteU16(0);
            WriteU16(0);
            WriteU32(0);
            WriteU32(entry.localHeaderOffset);
            WriteBytes(entry.fileName);
        }
        qint64 const cdSize = _File.pos() - cdStart;
        quint16 const count = static_cast<quint16>(_Entries.size());

        WriteU32(0x06054b50u);
        WriteU16(0);
        WriteU16(0);
        WriteU16(count);
        WriteU16(count);
        WriteU32(static_cast<quint32>(cdSize));
        WriteU32(static_cast<quint32>(cdStart));
        WriteU16(0);

        _File.close();
    }

    //-----
    // Function: ZipCryptoReader::ReadU16()
    // Date: 13.09.2026
    // Little-endian uint16 from the zip file.
    //-----
    bool ZipCryptoReader::ReadU16(QFile& file, quint16& value)
    {
        char buf[2];
        if (file.read(buf, 2) != 2)
        {
            return false;
        }
        value = static_cast<quint16>(static_cast<quint8>(buf[0]))
            | (static_cast<quint16>(static_cast<quint8>(buf[1])) << 8);
        return true;
    }

    //-----
    // Function: ZipCryptoReader::ReadU32()
    // Date: 13.09.2026
    // Little-endian uint32 from the zip file.
    //-----
    bool ZipCryptoReader::ReadU32(QFile& file, quint32& value)
    {
        char buf[4];
        if (file.read(buf, 4) != 4)
        {
            return false;
        }
        value = static_cast<quint32>(static_cast<quint8>(buf[0]))
            | (static_cast<quint32>(static_cast<quint8>(buf[1])) << 8)
            | (static_cast<quint32>(static_cast<quint8>(buf[2])) << 16)
            | (static_cast<quint32>(static_cast<quint8>(buf[3])) << 24);
        return true;
    }

    //-----
    // Function: ZipCryptoReader::ReadBytes()
    // Date: 13.09.2026
    // Exact-size read; size 0 clears bytes.
    //-----
    bool ZipCryptoReader::ReadBytes(QFile& file, int size, QByteArray& bytes)
    {
        if (size < 0)
        {
            return false;
        }
        if (size == 0)
        {
            bytes.clear();
            return true;
        }
        bytes.resize(size);
        return file.read(bytes.data(), size) == size;
    }

    //-----
    // Function: ZipCryptoReader::LoadCentralDirectory()
    // Date: 13.09.2026
    // Locate EOCD, then parse central-directory file entries (skip folders).
    //-----
    bool ZipCryptoReader::LoadCentralDirectory(
        QFile& file, QList<Entry>& entries, QStringList& paths)
    {
        entries.clear();
        paths.clear();

        qint64 const fileSize = file.size();
        if (fileSize < 22)
        {
            return false;
        }

        qint64 const minPos = qMax(qint64(0), fileSize - 22 - 65535);
        qint64 eocdPos = -1;
        quint32 cdOffset = 0;
        quint16 entryCount = 0;

        for (qint64 pos = fileSize - 22; pos >= minPos; --pos)
        {
            if (!file.seek(pos))
            {
                return false;
            }
            quint32 sig = 0;
            if (!ReadU32(file, sig))
            {
                return false;
            }
            if (sig != 0x06054b50u)
            {
                continue;
            }
            quint16 disk = 0;
            quint16 cdDisk = 0;
            quint16 diskEntries = 0;
            quint16 totalEntries = 0;
            quint32 cdSize = 0;
            quint32 offset = 0;
            quint16 commentLen = 0;
            if (!ReadU16(file, disk) || !ReadU16(file, cdDisk) || !ReadU16(file, diskEntries)
                || !ReadU16(file, totalEntries) || !ReadU32(file, cdSize) || !ReadU32(file, offset)
                || !ReadU16(file, commentLen))
            {
                return false;
            }
            if (pos + 22 + static_cast<qint64>(commentLen) != fileSize)
            {
                continue;
            }
            eocdPos = pos;
            cdOffset = offset;
            entryCount = totalEntries;
            Q_UNUSED(disk);
            Q_UNUSED(cdDisk);
            Q_UNUSED(diskEntries);
            Q_UNUSED(cdSize);
            break;
        }
        if (eocdPos < 0)
        {
            return false;
        }
        if (!file.seek(cdOffset))
        {
            return false;
        }

        for (quint16 i = 0; i < entryCount; ++i)
        {
            quint32 sig = 0;
            if (!ReadU32(file, sig) || sig != 0x02014b50u)
            {
                return false;
            }
            quint16 versionMade = 0;
            quint16 versionNeed = 0;
            quint16 flags = 0;
            quint16 method = 0;
            quint16 dosTime = 0;
            quint16 dosDate = 0;
            quint32 crc = 0;
            quint32 compressedSize = 0;
            quint32 uncompressedSize = 0;
            quint16 nameLen = 0;
            quint16 extraLen = 0;
            quint16 commentLen = 0;
            quint16 diskStart = 0;
            quint16 intAttr = 0;
            quint32 extAttr = 0;
            quint32 localOff = 0;
            if (!ReadU16(file, versionMade) || !ReadU16(file, versionNeed) || !ReadU16(file, flags)
                || !ReadU16(file, method) || !ReadU16(file, dosTime) || !ReadU16(file, dosDate)
                || !ReadU32(file, crc) || !ReadU32(file, compressedSize)
                || !ReadU32(file, uncompressedSize) || !ReadU16(file, nameLen)
                || !ReadU16(file, extraLen) || !ReadU16(file, commentLen)
                || !ReadU16(file, diskStart) || !ReadU16(file, intAttr)
                || !ReadU32(file, extAttr) || !ReadU32(file, localOff))
            {
                return false;
            }
            QByteArray nameBytes;
            QByteArray extraBytes;
            QByteArray commentBytes;
            if (!ReadBytes(file, nameLen, nameBytes) || !ReadBytes(file, extraLen, extraBytes)
                || !ReadBytes(file, commentLen, commentBytes))
            {
                return false;
            }
            Q_UNUSED(versionMade);
            Q_UNUSED(versionNeed);
            Q_UNUSED(dosTime);
            Q_UNUSED(dosDate);
            Q_UNUSED(extraBytes);
            Q_UNUSED(commentBytes);
            Q_UNUSED(diskStart);
            Q_UNUSED(intAttr);
            Q_UNUSED(extAttr);

            QString path = QString::fromUtf8(nameBytes);
            path.replace(QLatin1Char('\\'), QLatin1Char('/'));
            if (path.endsWith(QLatin1Char('/')))
            {
                continue;
            }

            Entry entry;
            entry.path = path;
            entry.flags = flags;
            entry.method = method;
            entry.crc32 = crc;
            entry.compressedSize = compressedSize;
            entry.uncompressedSize = uncompressedSize;
            entry.localHeaderOffset = localOff;
            entries.append(entry);
            paths.append(path);
        }
        return true;
    }

    //-----
    // Function: ZipCryptoReader::ZipCryptoReader()
    // Changed: 14.09.2026 — Moved to AL_Behavior::Archive with TarZip.
    // Date: 13.09.2026
    // Open zipPath and parse the central directory; password is used in FileData().
    //-----
    ZipCryptoReader::ZipCryptoReader(QString const& filePath, QString const& password)
        : _PasswordBytes(password.toUtf8())
        , _Error(false)
        , _PasswordRejected(false)
    {
        _File.setFileName(filePath);
        if (!_File.open(QIODevice::ReadOnly))
        {
            _Error = true;
            return;
        }
        if (!LoadCentralDirectory(_File, _Entries, _FilePaths))
        {
            _Error = true;
        }
    }

    //-----
    // Function: ZipCryptoReader::ArchiveIsEncrypted()
    // Date: 13.09.2026
    // Central directory is plaintext; GP bit 0 means ZipCrypto on that entry.
    //-----
    bool ZipCryptoReader::ArchiveIsEncrypted(QString const& filePath)
    {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly))
        {
            return false;
        }
        QList<Entry> entries;
        QStringList paths;
        if (!LoadCentralDirectory(file, entries, paths))
        {
            return false;
        }
        for (Entry const& entry : entries)
        {
            if ((entry.flags & 0x0001u) != 0)
            {
                return true;
            }
        }
        return false;
    }

    //-----
    // Function: ZipCryptoReader::InflateRaw()
    // Date: 13.09.2026
    // ZIP method 8 is raw deflate (windowBits -15).
    //-----
    QByteArray ZipCryptoReader::InflateRaw(QByteArray const& deflated, quint32 uncompressedSize)
    {
        if (deflated.isEmpty())
        {
            return uncompressedSize == 0 ? QByteArray() : QByteArray();
        }

        z_stream strm{};
        if (inflateInit2(&strm, -MAX_WBITS) != Z_OK)
        {
            return QByteArray();
        }

        QByteArray out;
        int const hint = uncompressedSize > 0
            ? static_cast<int>(uncompressedSize)
            : qMax(64, deflated.size() * 4);
        out.resize(hint);
        strm.next_in = reinterpret_cast<Bytef*>(const_cast<char*>(deflated.constData()));
        strm.avail_in = static_cast<uInt>(deflated.size());
        strm.next_out = reinterpret_cast<Bytef*>(out.data());
        strm.avail_out = static_cast<uInt>(out.size());

        int ret = Z_OK;
        while (ret != Z_STREAM_END)
        {
            if (strm.avail_out == 0)
            {
                int const oldSize = out.size();
                out.resize(oldSize + 65536);
                strm.next_out = reinterpret_cast<Bytef*>(out.data()) + strm.total_out;
                strm.avail_out = static_cast<uInt>(out.size()) - static_cast<uInt>(strm.total_out);
            }
            ret = inflate(&strm, Z_NO_FLUSH);
            if (ret == Z_STREAM_ERROR || ret == Z_DATA_ERROR || ret == Z_MEM_ERROR
                || ret == Z_NEED_DICT)
            {
                inflateEnd(&strm);
                return QByteArray();
            }
        }
        inflateEnd(&strm);
        out.resize(static_cast<int>(strm.total_out));
        return out;
    }

    //-----
    // Function: ZipCryptoReader::Decrypt()
    // Date: 13.09.2026
    // ZipCrypto: 12-byte header (last plaintext byte = CRC high) then payload.
    //-----
    QByteArray ZipCryptoReader::Decrypt(QByteArray const& cipher, quint32 crc32)
    {
        if (cipher.size() < 12)
        {
            _Error = true;
            _PasswordRejected = true;
            return QByteArray();
        }

        quint32 keys[3];
        ZipCryptoInitKeys(keys, _PasswordBytes);

        QByteArray plain;
        plain.resize(cipher.size());
        for (int i = 0; i < cipher.size(); ++i)
        {
            quint8 const c = static_cast<quint8>(cipher.at(i));
            quint8 const stream = ZipCryptoStreamByte(keys);
            quint8 const p = static_cast<quint8>(c ^ stream);
            ZipCryptoUpdateKeys(keys, p);
            plain[i] = static_cast<char>(p);
        }

        quint8 const expected = static_cast<quint8>((crc32 >> 24) & 0xffu);
        if (static_cast<quint8>(plain.at(11)) != expected)
        {
            _Error = true;
            _PasswordRejected = true;
            return QByteArray();
        }
        return plain.mid(12);
    }

    //-----
    // Function: ZipCryptoReader::FileData()
    // Date: 13.09.2026
    // Skip the local file header, decrypt when GP bit 0 is set, then inflate/store.
    //-----
    QByteArray ZipCryptoReader::FileData(QString const& archivePath)
    {
        if (_Error || !_File.isOpen())
        {
            _Error = true;
            return QByteArray();
        }

        QString normalized = archivePath;
        normalized.replace(QLatin1Char('\\'), QLatin1Char('/'));

        Entry const* found = nullptr;
        for (Entry const& entry : _Entries)
        {
            if (entry.path.compare(normalized, Qt::CaseSensitive) == 0
                || entry.path.compare(normalized, Qt::CaseInsensitive) == 0)
            {
                found = &entry;
                break;
            }
        }
        if (found == nullptr)
        {
            _Error = true;
            return QByteArray();
        }

        if (!_File.seek(found->localHeaderOffset))
        {
            _Error = true;
            return QByteArray();
        }

        quint32 localSig = 0;
        quint16 localVer = 0;
        quint16 localFlags = 0;
        quint16 localMethod = 0;
        quint16 localTime = 0;
        quint16 localDate = 0;
        quint32 localCrc = 0;
        quint32 localComp = 0;
        quint32 localUncomp = 0;
        quint16 nameLen = 0;
        quint16 extraLen = 0;
        if (!ReadU32(_File, localSig) || localSig != 0x04034b50u
            || !ReadU16(_File, localVer) || !ReadU16(_File, localFlags)
            || !ReadU16(_File, localMethod) || !ReadU16(_File, localTime)
            || !ReadU16(_File, localDate) || !ReadU32(_File, localCrc)
            || !ReadU32(_File, localComp) || !ReadU32(_File, localUncomp)
            || !ReadU16(_File, nameLen) || !ReadU16(_File, extraLen))
        {
            _Error = true;
            return QByteArray();
        }
        QByteArray skipName;
        QByteArray skipExtra;
        if (!ReadBytes(_File, nameLen, skipName) || !ReadBytes(_File, extraLen, skipExtra))
        {
            _Error = true;
            return QByteArray();
        }
        Q_UNUSED(localVer);
        Q_UNUSED(localFlags);
        Q_UNUSED(localMethod);
        Q_UNUSED(localTime);
        Q_UNUSED(localDate);
        Q_UNUSED(localCrc);
        Q_UNUSED(localComp);
        Q_UNUSED(localUncomp);
        Q_UNUSED(skipName);
        Q_UNUSED(skipExtra);

        QByteArray payload;
        if (!ReadBytes(_File, static_cast<int>(found->compressedSize), payload))
        {
            _Error = true;
            return QByteArray();
        }

        bool const encrypted = (found->flags & 0x0001u) != 0;
        QByteArray body = payload;
        if (encrypted)
        {
            body = Decrypt(payload, found->crc32);
            if (_PasswordRejected || _Error)
            {
                return QByteArray();
            }
        }

        QByteArray data;
        if (found->method == 8)
        {
            data = InflateRaw(body, found->uncompressedSize);
            if (data.isEmpty() && found->uncompressedSize > 0)
            {
                _Error = true;
                if (encrypted)
                {
                    _PasswordRejected = true;
                }
                return QByteArray();
            }
        }
        else if (found->method == 0)
        {
            data = body;
        }
        else
        {
            _Error = true;
            return QByteArray();
        }

        if (found->uncompressedSize > 0
            || !data.isEmpty())
        {
            quint32 const got = static_cast<quint32>(
                ::crc32(0L, reinterpret_cast<Bytef const*>(data.constData()),
                    static_cast<uInt>(data.size())));
            if (got != found->crc32)
            {
                _Error = true;
                if (encrypted)
                {
                    _PasswordRejected = true;
                }
                return QByteArray();
            }
        }
        return data;
    }
}
