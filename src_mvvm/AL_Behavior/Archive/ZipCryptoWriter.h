#pragma once

#include <AL_Behavior/BuildOptionsH.h>

namespace AL_Behavior
{
    /*!
     * ZIP writer with traditional PKWARE ZipCrypto (Explorer / 7-Zip).
     * Added: 13.09.2026
     * Changed: 14.09.2026 — Moved from AL_Model so G-Lib and Project share one zipper.
     *
     * Used by TarZip when the user sets a password. Does not replace
     * QXlsx::ZipWriter (plain ZIP when the password is empty).
     */
    class ZipCryptoWriter
    {
    public:
        /*!
         * Create/overwrite zipPath and encrypt entries with password.
         * Added: 13.09.2026
         *
         * @param [in] filePath Destination .zip path.
         * @param [in] password ZipCrypto password (non-empty).
         */
        ZipCryptoWriter(QString const& filePath, QString const& password);
        ~ZipCryptoWriter();

        /*!
         * Deflate then ZipCrypto-encrypt one archive entry.
         * Added: 13.09.2026
         *
         * @param [in] archivePath Forward-slash path inside the zip.
         * @param [in] data Uncompressed file bytes.
         */
        void AddFile(QString const& archivePath, QByteArray const& data);

        /*!
         * True after a write or open failure.
         * Added: 13.09.2026
         */
        bool Error() const { return _Error; }

        /*!
         * Write the central directory and close the file.
         * Added: 13.09.2026
         */
        void Close();

    private:
        struct CentralEntry
        {
            QByteArray fileName;
            quint16 flags = 0;
            quint16 method = 0;
            quint16 dosTime = 0;
            quint16 dosDate = 0;
            quint32 crc32 = 0;
            quint32 compressedSize = 0;
            quint32 uncompressedSize = 0;
            quint32 localHeaderOffset = 0;
        };

        void WriteU16(quint16 value);
        void WriteU32(quint32 value);
        void WriteBytes(QByteArray const& bytes);
        QByteArray DeflateRaw(QByteArray const& data) const;
        QByteArray Encrypt(QByteArray const& plain, quint32 crc32) const;
        void InitKeys(quint32 keys[3]) const;
        static void UpdateKeys(quint32 keys[3], quint8 byte);
        static quint8 DecryptByte(quint32 const keys[3]);

        //! Output zip file. Added: 13.09.2026
        QFile _File;
        //! ZipCrypto password bytes (UTF-8). Added: 13.09.2026
        QByteArray _PasswordBytes;
        //! Central-directory records written on Close(). Added: 13.09.2026
        QList<CentralEntry> _Entries;
        //! Sticky I/O or deflate failure. Added: 13.09.2026
        bool _Error;
        //! True after Close(). Added: 13.09.2026
        bool _Closed;
    };

    /*!
     * ZIP reader for plain and ZipCrypto-encrypted archives.
     * Added: 13.09.2026
     * Changed: 14.09.2026 — Moved from AL_Model with ZipCryptoWriter.
     *
     * Central-directory names are readable without a password. File payloads
     * need the password when ArchiveIsEncrypted() is true.
     */
    class ZipCryptoReader
    {
    public:
        /*!
         * Open zipPath and parse the central directory.
         * Added: 13.09.2026
         *
         * @param [in] filePath Source .zip path.
         * @param [in] password ZipCrypto password; unused for plain ZIPs.
         */
        ZipCryptoReader(QString const& filePath, QString const& password);

        /*!
         * True when any local/central entry has the traditional encrypt flag.
         * Added: 13.09.2026
         *
         * @param [in] filePath Source .zip path.
         * @return True when a password is required to extract files.
         */
        static bool ArchiveIsEncrypted(QString const& filePath);

        /*!
         * True when the zip file opened and the directory parsed.
         * Added: 13.09.2026
         */
        bool Exists() const { return !_Error && _File.isOpen(); }

        /*!
         * True after parse, decrypt, or inflate failure (including bad password).
         * Added: 13.09.2026
         */
        bool Error() const { return _Error; }

        /*!
         * Archive paths (forward slashes), same role as QXlsx::ZipReader::filePaths.
         * Added: 13.09.2026
         */
        QStringList FilePaths() const { return _FilePaths; }

        /*!
         * Inflate (and decrypt when needed) one archive entry.
         * Added: 13.09.2026
         *
         * @param [in] archivePath Path returned by FilePaths().
         * @return File bytes, or empty on failure.
         */
        QByteArray FileData(QString const& archivePath);

        /*!
         * True when decrypt rejected the password (header or CRC).
         * Added: 13.09.2026
         */
        bool PasswordRejected() const { return _PasswordRejected; }

    private:
        struct Entry
        {
            QString path;
            quint16 flags = 0;
            quint16 method = 0;
            quint32 crc32 = 0;
            quint32 compressedSize = 0;
            quint32 uncompressedSize = 0;
            quint32 localHeaderOffset = 0;
        };
        static bool ReadU16(QFile& file, quint16& value);
        static bool ReadU32(QFile& file, quint32& value);
        static bool ReadBytes(QFile& file, int size, QByteArray& bytes);
        static bool LoadCentralDirectory(QFile& file, QList<Entry>& entries, QStringList& paths);
        QByteArray InflateRaw(QByteArray const& deflated, quint32 uncompressedSize);
        QByteArray Decrypt(QByteArray const& cipher, quint32 crc32);

        //! Source zip. Added: 13.09.2026
        QFile _File;
        //! ZipCrypto password bytes (UTF-8). Added: 13.09.2026
        QByteArray _PasswordBytes;
        //! Parsed central-directory entries. Added: 13.09.2026
        QList<Entry> _Entries;
        //! Archive paths in directory order. Added: 13.09.2026
        QStringList _FilePaths;
        //! Sticky parse/decrypt/inflate failure. Added: 13.09.2026
        bool _Error;
        //! True when ZipCrypto header or CRC shows a wrong password. Added: 13.09.2026
        bool _PasswordRejected;
    };
}
