#include <IPXACTModels/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: File.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 16.09.2015
//
// Description:
// Describes the ipxact:file element.
//-----------------------------------------------------------------------------
#include "File.h"

#include <AL_Comm/Props/RepoMacroPathResolve.h>

namespace AL_IPXACTModels
{

//-----------------------------------------------------------------------------
// Function: File::File()
//-----------------------------------------------------------------------------
File::File(QString const& filePath /* = QString() */, QString const& fileType /* = QString() */) :
Extendable(),
fileId_(),
attributes_(),
name_(filePath),
fileName_(),
isPresent_(),
fileTypes_(new QStringList()),
structural_(false),
includeFile_(false),
externalDeclarations_(false),
logicalName_(),
logicalNameDefault_(false),
exportedNames_(new QStringList()),
buildCommand_(),
dependencies_(new QStringList()),
defines_(new QList<QSharedPointer<NameValuePair> > ()),
imageTypes_(new QStringList()),
description_(),
pendingHash_()
{
#ifdef _DEBUG

    if (filePath.startsWith("/home/TSMC_DK/")) {
        Q_ASSERT(false);
    }

#endif

	parseFileName();

    if (!fileType.isEmpty())
    {
        fileTypes_->append(fileType);
    }
}

//-----------------------------------------------------------------------------
// Function: File::File()
//-----------------------------------------------------------------------------
File::File(const File& other) :
Extendable(other),
fileId_(other.fileId_),
attributes_(other.attributes_),
name_(other.name_),
fileName_(other.fileName_),
isPresent_(other.isPresent_),
fileTypes_(new QStringList()),
structural_(other.structural_),
includeFile_(other.includeFile_),
externalDeclarations_(other.externalDeclarations_),
logicalName_(other.logicalName_),
logicalNameDefault_(other.logicalNameDefault_),
exportedNames_(new QStringList()),
buildCommand_(),
dependencies_(new QStringList()),
defines_(new QList<QSharedPointer<NameValuePair> > ()),
imageTypes_(new QStringList()),
description_(other.description_),
pendingHash_(other.pendingHash_)
{
    copyBuildCommand(other);
    copyDefines(other);
    copyStringLists(other);
}

//-----------------------------------------------------------------------------
// Function: File::operator=()
//-----------------------------------------------------------------------------
File& File::operator=(const File &other)
{
    if (this != & other)
    {
        Extendable::operator=(other);
        fileId_ = other.fileId_;
        attributes_ = other.attributes_;
        name_ = other.name_;
        isPresent_ = other.isPresent_;
        structural_ = other.structural_;
        includeFile_ = other.includeFile_;
        externalDeclarations_ = other.externalDeclarations_;
        logicalName_ = other.logicalName_;
        logicalNameDefault_ = other.logicalNameDefault_;
        description_ = other.description_;
        pendingHash_ = other.pendingHash_;
        
        buildCommand_.clear();
        copyBuildCommand(other);
        defines_->clear();
        copyDefines(other);
        fileTypes_->clear();
        exportedNames_->clear();
        dependencies_->clear();
        imageTypes_->clear();
        copyStringLists(other);
    }
    return *this;
}

//-----------------------------------------------------------------------------
// Function: File::~File()
//-----------------------------------------------------------------------------
File::~File()
{

}

//-----------------------------------------------------------------------------
// Function: File::operator==()
//-----------------------------------------------------------------------------
bool File::operator==( const File& other ) const
{
    return name_ == other.name_;
}

//-----------------------------------------------------------------------------
// Function: File::operator!=()
//-----------------------------------------------------------------------------
bool File::operator!=( const File& other ) const
{
    return !operator==(other);
}

//-----------------------------------------------------------------------------
// Function: File::getFileId()
//-----------------------------------------------------------------------------
QString File::getFileId() const
{
    return fileId_;
}

//-----------------------------------------------------------------------------
// Function: File::setFileId()
//-----------------------------------------------------------------------------
void File::setFileId(QString const& fileId)
{
    fileId_ = fileId;
}

//-----------------------------------------------------------------------------
// Function: File::getAttributes()
//-----------------------------------------------------------------------------
QMap<QString, QString> File::getAttributes() const
{
    return attributes_;
}

//-----------------------------------------------------------------------------
// Function: File::setAttributes()
//-----------------------------------------------------------------------------
void File::setAttributes(QMap<QString, QString> const& newAttributes)
{
	attributes_.clear();
	attributes_ = newAttributes;
}

//-----------------------------------------------------------------------------
// Function: File::name()
//-----------------------------------------------------------------------------
QString File::name() const
{
    return name_;
}

//-----
// Function: File::GetAbsolutePathFileName()
// Changed: 16.11.2026 — Pass repoAwmDir through for REPO_AWM.
// Changed: 13.11.2026 — $(REPO_*) and ${REPO_*} go through
// AL_Comm::Props::TryResolveRepoMacroFilePath with the caller-supplied roots.
// A known macro whose root is empty keeps the macro text for the baseDir join
// and is not stripped by the generic ${VAR} rule.
// Changed: 05.11.2026 — POSIX absolute paths (leading '/') are remote names and
// are returned with flags unchanged. Drive-letter absolute paths return empty
// instead of Q_ASSERT so the Verilog-list walk can report the file.
//-----
QString File::GetAbsolutePathFileName(const QString& baseDir, const QString& repoDesignDir,
	const QString& repoSimDir, const QString& repoImplDir, const QString& repoToolDir,
	const QString& repoAwmDir) const
{
    QString path = name_.trimmed();
    if (path.isEmpty())
        return QString();
    
	auto makeResultWithPath = [this](const QString& pathPart) -> QString {
		QString resultString;
		QString strFlags = this->getFlags();
		if (strFlags.length() > 0) {
			resultString += strFlags + QLatin1Char(' ');
		}
		resultString += pathPart;
		return resultString;
	};

	// Changed: 13.11.2026 — Same $(REPO_*) / ${REPO_*} matcher as AL_Comm::Props.
	// Caller roots stay in effect, including remote Default_* directories.
	QString expandedPath;
	const bool knownRepoMacro = AL_Comm::Props::TryResolveRepoMacroFilePath(
		path,
		repoDesignDir,
		repoSimDir,
		repoImplDir,
		repoToolDir,
		repoAwmDir,
		&expandedPath);
	if (knownRepoMacro && !expandedPath.isEmpty())
	{
		return makeResultWithPath(expandedPath);
	}

    // Changed: 05.11.2026 — On Windows, QDir::isAbsolutePath is true for a leading '/'.
    // Those POSIX paths (TSMC_DK, AL_DK, /soc_home, and any other remote root) stay
    // as the stored name. A drive-letter absolute path is not a stored file name.
    if (QDir::isAbsolutePath(path))
    {
        if (!path.startsWith(QLatin1Char('/')))
        {
            return QString();
        }
        return makeResultWithPath(name_);
    }

    // ex1: strip leading "${VAR}/" or "${VAR}" to get relative part.
    // Changed: 13.11.2026 — Skip this strip for a known REPO_* macro so an empty
    // root keeps ${REPO_SIM}/... instead of joining the remainder to baseDir.
    if (!knownRepoMacro)
    {
        QRegularExpression varRe(QStringLiteral("^\\$\\{[^}]+\\}/?"));
        QRegularExpressionMatch match = varRe.match(path);
        if (match.hasMatch())
            path = path.mid(match.capturedLength());
    }
    if (path.isEmpty())
        return QDir(baseDir).absolutePath();

    //if (path.contains("tcb013ghp.v")) {
     //   ALOGD("Debug");
    //    ALOGD("baseDir=" << baseDir);
    //    ALOGD("path=" << path);
    //    ALOGD("QDir(baseDir).absoluteFilePath(path)=" << QDir(baseDir).absoluteFilePath(path) );
    //    ALOGD("QDir(baseDir).absoluteFilePath(path)=" << QDir::cleanPath(QDir(baseDir).absoluteFilePath(path)) );
    //}

    // ex4, ex5: resolve relative path against baseDir (normalizes ".", "..")
    return makeResultWithPath(QDir::cleanPath(QDir(baseDir).absoluteFilePath(path)));
}

//-----------------------------------------------------------------------------
// Function: File::setName()
//-----------------------------------------------------------------------------
void File::setName(QString const& newName)
{
    name_ = newName;
	parseFileName();
}

//-----------------------------------------------------------------------------
// Function: File::getIsPresent()
//-----------------------------------------------------------------------------
QString File::getIsPresent() const
{
    return isPresent_;
}

//-----------------------------------------------------------------------------
// Function: File::setIsPresent()
//-----------------------------------------------------------------------------
void File::setIsPresent(QString const& newIsPresent)
{
    isPresent_ = newIsPresent;
}

//-----------------------------------------------------------------------------
// Function: File::getFileTypes()
//-----------------------------------------------------------------------------
QSharedPointer<QStringList> File::getFileTypes() const
{
    return fileTypes_;
}

//-----------------------------------------------------------------------------
// Function: File::setFileTypes()
//-----------------------------------------------------------------------------
void File::setFileTypes( QSharedPointer<QStringList> fileTypes )
{
    fileTypes_->clear();
    fileTypes_ = fileTypes;
}

//-----------------------------------------------------------------------------
// Function: File::isStructural()
//-----------------------------------------------------------------------------
bool File::isStructural() const
{
    return structural_;
}

//-----------------------------------------------------------------------------
// Function: File::setStructural()
//-----------------------------------------------------------------------------
void File::setStructural(bool structuralStatus)
{
    structural_ = structuralStatus;
}

//-----------------------------------------------------------------------------
// Function: File::getIncludeFile()
//-----------------------------------------------------------------------------
bool File::isIncludeFile() const
{
    return includeFile_;
}

//-----------------------------------------------------------------------------
// Function: File::setIncludeFile()
//-----------------------------------------------------------------------------
void File::setIncludeFile(bool includeFile)
{
    includeFile_ = includeFile;
}

//-----------------------------------------------------------------------------
// Function: File::isLibraryFile()
//-----------------------------------------------------------------------------
bool File::isLibraryFile() const
{
    return getFlags().split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts)
        .contains(QStringLiteral("-v"));
}

//-----------------------------------------------------------------------------
// Function: File::setLibraryFile()
//-----------------------------------------------------------------------------
void File::setLibraryFile(bool libraryFile)
{
    QStringList flags;
    if (buildCommand_)
    {
        flags = buildCommand_->getFlags().split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
    }
    flags.removeAll(QStringLiteral("-v"));
    if (libraryFile)
    {
        flags.prepend(QStringLiteral("-v"));
    }
    if (!buildCommand_)
    {
        if (flags.isEmpty())
        {
            return;
        }
        buildCommand_ = QSharedPointer<BuildCommand>(new BuildCommand());
    }
    buildCommand_->setFlags(flags.join(QLatin1Char(' ')));
}

//-----------------------------------------------------------------------------
// Function: File::getExternalDeclarations()
//-----------------------------------------------------------------------------
bool File::hasExternalDeclarations() const
{
    return externalDeclarations_;
}

//-----------------------------------------------------------------------------
// Function: File::setExternalDeclarations()
//-----------------------------------------------------------------------------
void File::setExternalDeclarations(bool externalDeclarations)
{
    externalDeclarations_ = externalDeclarations;
}

//-----------------------------------------------------------------------------
// Function: File::getLogicalName()
//-----------------------------------------------------------------------------
QString File::getLogicalName() const
{
    return logicalName_;
}

//-----------------------------------------------------------------------------
// Function: File::setLogicalName()
//-----------------------------------------------------------------------------
void File::setLogicalName(QString const& logicalName)
{
    logicalName_ = logicalName;
}

//-----------------------------------------------------------------------------
// Function: File::getLogicalNameDefault()
//-----------------------------------------------------------------------------
bool File::isLogicalNameDefault() const
{
    return logicalNameDefault_;
}

//-----------------------------------------------------------------------------
// Function: File::setLogicalNameDefault()
//-----------------------------------------------------------------------------
void File::setLogicalNameDefault(bool logicalNameDefault)
{
    logicalNameDefault_ = logicalNameDefault;
}

//-----------------------------------------------------------------------------
// Function: File::getExportedNames()
//-----------------------------------------------------------------------------
QSharedPointer<QStringList> File::getExportedNames() const
{
    return exportedNames_;
}

//-----------------------------------------------------------------------------
// Function: File::setExportedNames()
//-----------------------------------------------------------------------------
void File::setExportedNames(QSharedPointer<QStringList> exportedNames)
{
	exportedNames_->clear();
	exportedNames_ = exportedNames;
}

//-----------------------------------------------------------------------------
// Function: File::getBuildcommand()
//-----------------------------------------------------------------------------
QSharedPointer<BuildCommand> File::getBuildCommand() const
{
    if (buildCommand_)
    {
        return buildCommand_;
    }
    else
    {
        return QSharedPointer<BuildCommand>();
    }
}

//-----------------------------------------------------------------------------
// Function: File::setBuildcommand()
//-----------------------------------------------------------------------------
void File::setBuildcommand( QSharedPointer<BuildCommand> newBuildCommand)
{
    buildCommand_ = newBuildCommand;
}

//-----------------------------------------------------------------------------
// Function: File::getDependencies() 
//-----------------------------------------------------------------------------
QSharedPointer<QStringList> File::getDependencies() const
{
    return dependencies_;
}

//-----------------------------------------------------------------------------
// Function: File::setDependencies()
//-----------------------------------------------------------------------------
void File::setDependencies(QSharedPointer<QStringList> newDependecies)
{
    dependencies_->clear();
    dependencies_ = newDependecies;
}

//-----------------------------------------------------------------------------
// Function: File::getDefines()
//-----------------------------------------------------------------------------
QSharedPointer<QList<QSharedPointer<NameValuePair> > > File::getDefines()
{
    return defines_;
}

//-----------------------------------------------------------------------------
// Function: File::setDefines()
//-----------------------------------------------------------------------------
void File::setDefines(QSharedPointer<QList<QSharedPointer<NameValuePair> > > newDefines)
{
    defines_ = newDefines;
}

//-----------------------------------------------------------------------------
// Function: File::getImageTypes()
//-----------------------------------------------------------------------------
QSharedPointer<QStringList> File::getImageTypes()
{
    return imageTypes_;
}

//-----------------------------------------------------------------------------
// Function: File::setImageTypes()
//-----------------------------------------------------------------------------
void File::setImageTypes(QSharedPointer<QStringList> newImageTypes)
{
	imageTypes_->clear();
	imageTypes_ = newImageTypes;
}

//-----------------------------------------------------------------------------
// Function: File::getDescription()
//-----------------------------------------------------------------------------
QString File::getDescription() const
{
    return description_;
}

//-----------------------------------------------------------------------------
// Function: File::setDescription()
//-----------------------------------------------------------------------------
void File::setDescription(QString const& description)
{
    description_ = description;
}

//-----------------------------------------------------------------------------
// Function: File::getLastHash()
//-----------------------------------------------------------------------------
QString File::getLastHash() const
{
    foreach (QSharedPointer<VendorExtension> extension, *getVendorExtensions())
    {
        if (extension->type() == QLatin1String("kactus2:hash"))
        {
            QSharedPointer<Kactus2Value> hashExtension = extension.dynamicCast<Kactus2Value>();
            return hashExtension->value();
        }
    }

    return QString();
}

//-----------------------------------------------------------------------------
// Function: File::setLastHash()
//-----------------------------------------------------------------------------
void File::setLastHash(QString const& newHash)
{
    foreach (QSharedPointer<VendorExtension> extension, *getVendorExtensions())
    {
        if (extension->type() == QLatin1String("kactus2:hash"))
        {
            if (newHash.isEmpty())
            {
                getVendorExtensions()->removeAll(extension);
            }
            else
            {
                QSharedPointer<Kactus2Value> hashExtension = extension.dynamicCast<Kactus2Value>();
                hashExtension->setValue(newHash);
            }
            return;
        }
    }

    if (!newHash.isEmpty())
    {
        QSharedPointer<Kactus2Value> hashExtension (new Kactus2Value(QStringLiteral("kactus2:hash"), newHash));
        getVendorExtensions()->append(hashExtension);
    }
}

//-----------------------------------------------------------------------------
// Function: File::getPendingHash()
//-----------------------------------------------------------------------------
QString File::getPendingHash() const
{
    return pendingHash_;
}

//-----------------------------------------------------------------------------
// Function: File::setPendingHash()
//-----------------------------------------------------------------------------
void File::setPendingHash(QString const& hash)
{
    pendingHash_ = hash;
}

//-----------------------------------------------------------------------------
// Function: File::matchesFileType()
//-----------------------------------------------------------------------------
bool File::matchesFileType( const QStringList& fileTypes ) const
{
    foreach (QString fileType, fileTypes)
    {
        if (fileTypes_->contains(fileType))
        {
            return true;
        }
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: File::matchesFileType()
//-----------------------------------------------------------------------------
bool File::matchesFileType( const QString& fileType ) const
{
    if (fileTypes_->contains(fileType))
    {
        return true;
    }
    else
    {
        return false;
    }
}

//-----------------------------------------------------------------------------
// Function: File::setFileTypes()
// Changed: 13.09.2026 — When QSettings has no suffix mapping, fall back to
// GetFileTypeIdWithFileExtenstion (e.g. .sdc → SDC).
//-----------------------------------------------------------------------------
void File::setFileTypes( QSettings& settings )
{
    QFileInfo info(name_);
    QStringList types = FileTypes::getFileTypes(settings, info.suffix());

    // Changed: 13.09.2026 — Settings FileTypes/*/Extensions often omit sdc;
    // use the built-in extension map so Drop of *.sdc still gets type SDC.
    if (types.isEmpty())
    {
        const FileTypes::EFileIdx eIdx = FileTypes::GetFileTypeIdWithFileExtenstion(name_);
        if (FileTypes::IsValid(eIdx))
        {
            types.append(FileTypes::GetFileTypeString(eIdx));
        }
    }

    QSharedPointer<QStringList> fileTypes (new QStringList(types));
    setFileTypes(fileTypes);
}

//-----------------------------------------------------------------------------
// Function: File::addFileType()
//-----------------------------------------------------------------------------
void File::addFileType(const QString fileType)
{
    if (!fileTypes_->contains(fileType))
    {
        fileTypes_->append(fileType);
    }
}

//-----------------------------------------------------------------------------
// Function: File::clearFileTypes()
//-----------------------------------------------------------------------------
void File::clearFileTypes()
{
    fileTypes_->clear();
}

//-----------------------------------------------------------------------------
// Function: File::clearDefines()
//-----------------------------------------------------------------------------
void File::clearDefines()
{
    defines_->clear();
}

//-----------------------------------------------------------------------------
// Function: File::getCommand()
//-----------------------------------------------------------------------------
QString File::getCommand() const
{
    if (buildCommand_ && !buildCommand_->getCommand().isEmpty())
    {
        return buildCommand_->getCommand();
    }
    else
    {
        return QString();
    }
}

//-----------------------------------------------------------------------------
// Function: File::getFlags()
//-----------------------------------------------------------------------------
QString File::getFlags() const
{
    QString flags;

    if (buildCommand_)
    {
        if (!buildCommand_->getReplaceDefaultFlags().isEmpty())
        {
            return buildCommand_->getFlags();
        }
        else
        {
            flags += buildCommand_->getFlags();
        }
        flags.append(QLatin1Char(' '));
    }

    return flags;
}

//-----------------------------------------------------------------------------
// Function: File::isRTLFile()
//-----------------------------------------------------------------------------
bool File::isRTLFile() const
{
    foreach (QString fileType, *fileTypes_)
    {
        if (fileType == QLatin1String("vhdlSource") || fileType == QLatin1String("vhdlSource-87") ||
            fileType == QLatin1String("vhdlSource-93") || fileType == QLatin1String("verilogSource") ||
            fileType == QLatin1String("verilogSource-95") || fileType == QLatin1String("verilogSource-2001"))
        {
            return true;
        }
    }
    return false;
}

//-----------------------------------------------------------------------------
// Function: File::isVhdlFile()
//-----------------------------------------------------------------------------
bool File::isVhdlFile() const
{
    foreach (QString fileType, *fileTypes_)
    {
        if (fileType.compare(QLatin1String("vhdlSource"), Qt::CaseInsensitive) == 0 ||
            fileType.compare(QLatin1String("vhdlSource-87"), Qt::CaseInsensitive) == 0 ||
            fileType.compare(QLatin1String("vhdlSource-93"), Qt::CaseInsensitive) == 0)
        {
            return true;
        }
    }
    return false;
}

//-----------------------------------------------------------------------------
// Function: File::isVerilogFile()
// Changed: 05.11.2026 — Treat systemVerilogSource and the 3.0, 3.1, and 3.1a
// variants as Verilog sources so generated file lists include .sv files.
//-----------------------------------------------------------------------------
bool File::isVerilogFile() const
{
    foreach (QString fileType, *fileTypes_)
    {
        if (fileType.compare(QLatin1String("verilogSource"), Qt::CaseInsensitive) == 0 ||
            fileType.compare(QLatin1String("verilogSource-95"), Qt::CaseInsensitive) == 0 ||
            fileType.compare(QLatin1String("verilogSource-2001"), Qt::CaseInsensitive) == 0 ||
            fileType.compare(QLatin1String("systemVerilogSource"), Qt::CaseInsensitive) == 0 ||
            fileType.compare(QLatin1String("systemVerilogSource-3.0"), Qt::CaseInsensitive) == 0 ||
            fileType.compare(QLatin1String("systemVerilogSource-3.1"), Qt::CaseInsensitive) == 0 ||
            fileType.compare(QLatin1String("systemVerilogSource-3.1a"), Qt::CaseInsensitive) == 0)
        {
            return true;
        }
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: File::setCommand()
//-----------------------------------------------------------------------------
void File::setCommand( const QString& buildCommand )
{
    if (!buildCommand_)
    {
        buildCommand_ = QSharedPointer<BuildCommand>(new BuildCommand());
    }

    buildCommand_->setCommand(buildCommand);
}

//-----------------------------------------------------------------------------
// Function: File::setBuildFlags()
//-----------------------------------------------------------------------------
void File::setBuildFlags(QString const& buildFlags, QString const& replaceDefaultFlags)
{
    if (!buildCommand_)
    {
        buildCommand_ = QSharedPointer<BuildCommand>(new BuildCommand());
    }
    buildCommand_->setFlags(buildFlags);
    buildCommand_->setReplaceDefaultFlags(replaceDefaultFlags);
}

//-----------------------------------------------------------------------------
// Function: File::getFileName()
//-----------------------------------------------------------------------------
QString File::getFileName() const
{
	return fileName_;
}

//-----------------------------------------------------------------------------
// Function: File::parseFileName()
//-----------------------------------------------------------------------------
void File::parseFileName()
{
	QFileInfo fileInfo(name_);
	fileName_ = fileInfo.fileName();
}

//-----------------------------------------------------------------------------
// Function: File::copyBuildCommand()
//-----------------------------------------------------------------------------
void File::copyBuildCommand(const File& other)
{
    if (other.buildCommand_)
    {
        buildCommand_ = QSharedPointer<BuildCommand> (new BuildCommand(*other.buildCommand_.data()));
    }
}

//-----------------------------------------------------------------------------
// Function: File::copyDefines()
//-----------------------------------------------------------------------------
void File::copyDefines(const File& other)
{
    foreach (QSharedPointer<NameValuePair> definition, *other.defines_)
    {
        if (definition)
        {
            QSharedPointer<NameValuePair> copy =
                QSharedPointer<NameValuePair>(new NameValuePair(*definition.data()));
            defines_->append(copy);
        }
    }
}

//-----------------------------------------------------------------------------
// Function: File::copyStringLists()
//-----------------------------------------------------------------------------
void File::copyStringLists(const File& other)
{
    foreach (QString fileType, *other.fileTypes_)
    {
        fileTypes_->append(fileType);
    }
    foreach (QString exportedName, *other.exportedNames_)
    {
        exportedNames_->append(exportedName);
    }
    foreach (QString dependency, *other.dependencies_)
    {
        dependencies_->append(dependency);
    }
    foreach (QString imageType, *other.imageTypes_)
    {
        imageTypes_->append(imageType);
    }
}

} // namespace AL_IPXACTModels