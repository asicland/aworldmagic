//-----------------------------------------------------------------------------
// File: ProjectLibraryDependencyCompletenessEvaluator.cpp
//-----------------------------------------------------------------------------
// Project: AWM
//
// Description:
// Read-only project library dependency completeness checks.
//-----------------------------------------------------------------------------

#include <AWorldMagicAPI/BuildOptions.h>

#include <AWorldMagicAPI/ProjectLibraryDependencyCompletenessEvaluator.h>

#include <IPXACTModels/Component/AbstractionType.h>
#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/Component.h>

#include <IPXACTModels/common/Document.h>

#include <KactusAPI/DocumentFileAccess.h>
#include <KactusAPI/LibraryInterface.h>

#include <QCryptographicHash>
#include <algorithm>



namespace AL_AwmApi
{
    namespace
    {
        QString dependencyKey(const VLNV& vlnv)
        {
            return vlnv.toString();
        }

        QString issueSortKey(const ProjectLibraryDependencyCompletenessEvaluator::Issue& issue)
        {
            return QStringLiteral("%1|%2|%3|%4")
                .arg(ProjectLibraryDependencyCompletenessEvaluator::classificationName(issue.classification))
                .arg(issue.dependencyVLNV.toString())
                .arg(issue.sourceComponentVLNV.toString())
                .arg(issue.sourceBusInterfaceName);
        }

        QString normalizedProjectRoot(const QString& path)
        {
            const QString trimmed = QDir::cleanPath(path.trimmed());

            if (trimmed.isEmpty())
            {
                return QString();
            }

            QFileInfo info(trimmed);

            if (info.fileName() == QStringLiteral("library"))
            {
                QDir dir(trimmed);
                dir.cdUp();

                return QDir::cleanPath(dir.absolutePath());
            }
            return QDir::cleanPath(info.absoluteFilePath());
        }

        QString libraryPathForProjectRoot(const QString& projectRoot)
        {
            const QString normalized = normalizedProjectRoot(projectRoot);

            if (normalized.isEmpty())
            {
                return QString();
            }

            return QDir(normalized).absoluteFilePath(QStringLiteral("library"));
        }

        QSharedPointer<AL_IPXACTModels::BusInterface> findBusInterface(const QSharedPointer<const AL_IPXACTModels::Component>& component, const QString& busInterfaceName)
        {
            if (component.isNull() || component->getBusInterfaces().isNull())
            {
                return QSharedPointer<AL_IPXACTModels::BusInterface>();
            }

            const QString targetName = busInterfaceName.trimmed();

            for (const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface : *component->getBusInterfaces())
            {
                if (!busInterface.isNull() && busInterface->name().trimmed() == targetName)
                {
                    return busInterface;
                }
            }
            return QSharedPointer<AL_IPXACTModels::BusInterface>();
        }

        void appendUniqueIssue(QVector<ProjectLibraryDependencyCompletenessEvaluator::Issue>* issues,
            const ProjectLibraryDependencyCompletenessEvaluator::Issue& issue)
        {
            if (issues == nullptr)
            {
                return;
            }

            const QString key = issueSortKey(issue);

            for (const ProjectLibraryDependencyCompletenessEvaluator::Issue& existing : *issues)
            {
                if (issueSortKey(existing) == key)
                {
                    return;
                }
            }
            issues->append(issue);
        }
    }

    bool ProjectLibraryDependencyCompletenessEvaluator::Result::hasBlockingIssues() const
    {
        return !missingBusDefinitions.isEmpty() ||
            !missingAbstractionDefinitions.isEmpty() ||
            !conflicts.isEmpty() ||
            !unreadableDocuments.isEmpty() ||
            !wrongDocumentTypes.isEmpty();
    }

    QString ProjectLibraryDependencyCompletenessEvaluator::Result::summaryText() const
    {
        QStringList lines;
        lines.append(QStringLiteral("Project library dependency completeness failed."));

        auto appendIssues =
            [&lines](const QString& title, const QVector<Issue>& issues)
            {
                if (issues.isEmpty())
                {
                    return;
                }

                lines.append(title + QStringLiteral(":"));

                for (const Issue& issue : issues)
                {
                    const QString path = issue.actualPath.trimmed().isEmpty() ? QStringLiteral("NONE") : issue.actualPath;

                    lines.append(QStringLiteral("  %1 | %2 | source=%3::%4 | path=%5")
                        .arg(classificationName(issue.classification))
                        .arg(issue.dependencyVLNV.toString())
                        .arg(issue.sourceComponentVLNV.toString())
                        .arg(issue.sourceBusInterfaceName.trimmed().isEmpty() ? QStringLiteral("NONE") : issue.sourceBusInterfaceName)
                        .arg(path));
                }
            };

        appendIssues(QStringLiteral("Missing BusDefinitions"), missingBusDefinitions);
        appendIssues(QStringLiteral("Missing AbstractionDefinitions"), missingAbstractionDefinitions);
        appendIssues(QStringLiteral("Same-VLNV conflicts"), conflicts);
        appendIssues(QStringLiteral("Unreadable documents"), unreadableDocuments);
        appendIssues(QStringLiteral("Wrong document types"), wrongDocumentTypes);

        return lines.join(QStringLiteral("\n"));
    }

    ProjectLibraryDependencyCompletenessEvaluator::Result ProjectLibraryDependencyCompletenessEvaluator::evaluateProjectRoots(const QStringList& projectRoots) const
    {
        Result result;

        const CandidateMap candidates = scanProjectRoots(projectRoots, &result);

        evaluateCandidateConflicts(candidates, &result);

        QList<QString> keys = candidates.keys();

        std::sort(keys.begin(), keys.end());

        for (const QString& key : keys)
        {
            const QVector<CandidateDocument> docs = candidates.value(key);

            if (docs.isEmpty())
            {
                continue;
            }

            const CandidateDocument document = docs.first();

            if (document.documentType != VLNV::COMPONENT || !document.readable)
            {
                continue;
            }

            QSharedPointer<const AL_IPXACTModels::Component> component = DocumentFileAccess::readDocument(document.path).dynamicCast<const AL_IPXACTModels::Component>();

            if (component.isNull())
            {
                Issue issue;
                issue.dependencyVLNV = document.vlnv;
                issue.expectedDocumentType = VLNV::COMPONENT;
                issue.actualDocumentType = document.documentType;
                issue.actualPath = document.path;
                issue.classification = Unreadable;
                result.unreadableDocuments.append(issue);

                continue;
            }

            evaluateComponentDependenciesFromCandidates(component, candidates, &result);
        }

        sortAndDeduplicate(&result);

        result.complete = !result.hasBlockingIssues();

        return result;
    }

    ProjectLibraryDependencyCompletenessEvaluator::Result ProjectLibraryDependencyCompletenessEvaluator::evaluateComponent(
            AL_KactusAPI::LibraryInterface* library,
            const VLNV& componentVLNV) const
    {
        Result result;

        if (library == nullptr || !componentVLNV.isValid())
        {
            result.complete = false;

            return result;
        }

        return evaluateComponentModel(library, componentVLNV, library->getModelReadOnly<AL_IPXACTModels::Component>(componentVLNV));
    }

    ProjectLibraryDependencyCompletenessEvaluator::Result ProjectLibraryDependencyCompletenessEvaluator::evaluateComponentModel(
            AL_KactusAPI::LibraryInterface* library,
            const VLNV& componentVLNV,
            QSharedPointer<const AL_IPXACTModels::Component> component) const
    {
        Result result;

        if (library == nullptr || component.isNull())
        {
            result.complete = false;

            return result;
        }

        if (!component->getBusInterfaces().isNull())
        {
            for (const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface : *component->getBusInterfaces())
            {
                if (busInterface.isNull())
                {
                    continue;
                }

                Result busResult = evaluateBusInterfaceModel(library, componentVLNV, busInterface);
                result.missingBusDefinitions += busResult.missingBusDefinitions;
                result.missingAbstractionDefinitions += busResult.missingAbstractionDefinitions;
                result.conflicts += busResult.conflicts;
                result.unreadableDocuments += busResult.unreadableDocuments;
                result.wrongDocumentTypes += busResult.wrongDocumentTypes;
            }
        }

        sortAndDeduplicate(&result);
        result.complete = !result.hasBlockingIssues();

        return result;
    }

    ProjectLibraryDependencyCompletenessEvaluator::Result ProjectLibraryDependencyCompletenessEvaluator::evaluateBusInterface(
            AL_KactusAPI::LibraryInterface* library,
            const VLNV& componentVLNV,
            const QString& busInterfaceName) const
    {
        Result result;

        if (library == nullptr || !componentVLNV.isValid())
        {
            result.complete = false;

            return result;
        }

        const QSharedPointer<const AL_IPXACTModels::Component> component = library->getModelReadOnly<AL_IPXACTModels::Component>(componentVLNV);
        const QSharedPointer<AL_IPXACTModels::BusInterface> busInterface = findBusInterface(component, busInterfaceName);

        if (busInterface.isNull())
        {
            result.complete = false;

            return result;
        }

        return evaluateBusInterfaceModel(library, componentVLNV, busInterface);
    }

    ProjectLibraryDependencyCompletenessEvaluator::Result ProjectLibraryDependencyCompletenessEvaluator::evaluateBusInterfaceModel(
            AL_KactusAPI::LibraryInterface* dependencyAuthority,
            const VLNV& componentVLNV,
            const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface) const
    {
        Result result;

        if (dependencyAuthority == nullptr || componentVLNV.isValid() == false || busInterface.isNull())
        {
            result.complete = false;

            return result;
        }

        CandidateMap candidates;

        const VLNV busType = busInterface->getBusType();

        if (busType.isValid())
        {
            QVector<CandidateDocument> busCandidates;

            CandidateDocument document;
            document.vlnv = busType;
            document.path = dependencyAuthority->getPath(busType);
            document.documentType = dependencyAuthority->getDocumentType(busType);

            bool readable = false;

            document.sha256 = sha256ForFile(document.path, &readable);
            document.readable = readable;

            if (dependencyAuthority->contains(busType))
            {
                busCandidates.append(document);
            }

            candidates.insert(dependencyKey(busType), busCandidates);

            evaluateBusInterfaceDependency(
                componentVLNV,
                busInterface->name(),
                busType,
                VLNV::BUSDEFINITION,
                candidates,
                &result);
        }

        if (!busInterface->getAbstractionTypes().isNull())
        {
            for (const QSharedPointer<AL_IPXACTModels::AbstractionType>& abstraction : *busInterface->getAbstractionTypes())
            {
                if (abstraction.isNull() ||
                    abstraction->getAbstractionRef().isNull() ||
                    !abstraction->getAbstractionRef()->isValid())
                {
                    continue;
                }

                const VLNV abstractionVLNV = *abstraction->getAbstractionRef().data();

                QVector<CandidateDocument> abstractionCandidates;

                CandidateDocument document;
                document.vlnv = abstractionVLNV;
                document.path = dependencyAuthority->getPath(abstractionVLNV);
                document.documentType = dependencyAuthority->getDocumentType(abstractionVLNV);

                bool readable = false;

                document.sha256 = sha256ForFile(document.path, &readable);
                document.readable = readable;

                if (dependencyAuthority->contains(abstractionVLNV))
                {
                    abstractionCandidates.append(document);
                }

                candidates.insert(dependencyKey(abstractionVLNV), abstractionCandidates);

                evaluateBusInterfaceDependency(
                    componentVLNV,
                    busInterface->name(),
                    abstractionVLNV,
                    VLNV::ABSTRACTIONDEFINITION,
                    candidates,
                    &result);
            }
        }

        sortAndDeduplicate(&result);

        result.complete = !result.hasBlockingIssues();

        return result;
    }

    QString ProjectLibraryDependencyCompletenessEvaluator::classificationName(Classification classification)
    {
        switch (classification)
        {
        case Missing:
            return QStringLiteral("MISSING");
        case ExactMatch:
            return QStringLiteral("EXACT_MATCH");
        case SameVlnvDifferentContent:
            return QStringLiteral("SAME_VLNV_DIFFERENT_CONTENT");
        case Unreadable:
            return QStringLiteral("UNREADABLE");
        case WrongDocumentType:
            return QStringLiteral("WRONG_DOCUMENT_TYPE");
        }

        return QStringLiteral("UNKNOWN");
    }

    QString ProjectLibraryDependencyCompletenessEvaluator::expectedTypeName(
        VLNV::IPXactType type)
    {
        if (type == VLNV::BUSDEFINITION)
        {
            return QStringLiteral("BusDefinition");
        }

        if (type == VLNV::ABSTRACTIONDEFINITION)
        {
            return QStringLiteral("AbstractionDefinition");
        }

        if (type == VLNV::COMPONENT)
        {
            return QStringLiteral("Component");
        }

        return QStringLiteral("Unknown");
    }

    QString ProjectLibraryDependencyCompletenessEvaluator::sha256ForFile(const QString& filePath, bool* readable)
    {
        if (readable != nullptr)
        {
            *readable = false;
        }

        QFile file(filePath);

        if (!file.open(QIODevice::ReadOnly))
        {
            return QString();
        }

        if (readable != nullptr)
        {
            *readable = true;
        }

        return QString::fromLatin1(QCryptographicHash::hash(file.readAll(), QCryptographicHash::Sha256).toHex());
    }

    ProjectLibraryDependencyCompletenessEvaluator::CandidateMap ProjectLibraryDependencyCompletenessEvaluator::scanProjectRoots(
            const QStringList& projectRoots,
            Result* result) const
    {
        CandidateMap candidates;
        QSet<QString> visitedRoots;
        QStringList normalizedRoots;

        for (const QString& projectRoot : projectRoots)
        {
            const QString normalized = normalizedProjectRoot(projectRoot);

            if (!normalized.isEmpty() && !visitedRoots.contains(normalized))
            {
                visitedRoots.insert(normalized);

                normalizedRoots.append(normalized);
            }
        }

        std::sort(normalizedRoots.begin(), normalizedRoots.end());

        for (const QString& projectRoot : normalizedRoots)
        {
            for (const CandidateDocument& candidate : scanLibraryRoot(projectRoot, result))
            {
                candidates[dependencyKey(candidate.vlnv)].append(candidate);
            }
        }

        QList<QString> keys = candidates.keys();

        for (const QString& key : keys)
        {
            QVector<CandidateDocument>& docs = candidates[key];

            std::sort(docs.begin(),
                docs.end(),
                [](const CandidateDocument& left, const CandidateDocument& right)
                {
                    return left.path < right.path;
                });
        }

        return candidates;
    }

    QVector<ProjectLibraryDependencyCompletenessEvaluator::CandidateDocument> ProjectLibraryDependencyCompletenessEvaluator::scanLibraryRoot(
            const QString& projectRoot,
            Result* result) const
    {
        QVector<CandidateDocument> documents;

        const QString libraryRoot = libraryPathForProjectRoot(projectRoot);

        if (libraryRoot.isEmpty() || !QFileInfo(libraryRoot).exists())
        {
            return documents;
        }

        QDirIterator iterator(libraryRoot, QStringList() << QStringLiteral("*.xml"), QDir::Files, QDirIterator::Subdirectories | QDirIterator::FollowSymlinks);

        while (iterator.hasNext())
        {
            const QString path = QFileInfo(iterator.next()).canonicalFilePath();

            bool readable = false;

            const QString sha = sha256ForFile(path, &readable);

            QSharedPointer<AL_IPXACTModels::Document> document = readable ? DocumentFileAccess::readDocument(path) : QSharedPointer<AL_IPXACTModels::Document>();

            if (document.isNull())
            {
                Issue issue;
                issue.actualPath = path;
                issue.classification = Unreadable;

                if (result != nullptr)
                {
                    result->unreadableDocuments.append(issue);
                }

                continue;
            }

            CandidateDocument candidate;
            candidate.vlnv = document->getVlnv();
            candidate.path = path;
            candidate.sha256 = sha;
            candidate.documentType = candidate.vlnv.getType();
            candidate.readable = readable;
            documents.append(candidate);
        }

        std::sort(documents.begin(),
            documents.end(),
            [](const CandidateDocument& left, const CandidateDocument& right)
            {
                if (left.vlnv.toString() == right.vlnv.toString())
                {
                    return left.path < right.path;
                }
                return left.vlnv.toString() < right.vlnv.toString();
            });

        return documents;
    }

    void ProjectLibraryDependencyCompletenessEvaluator::evaluateCandidateConflicts(
        const CandidateMap& candidates,
        Result* result) const
    {
        if (result == nullptr)
        {
            return;
        }

        for (auto it = candidates.constBegin(); it != candidates.constEnd(); ++it)
        {
            const QVector<CandidateDocument>& docs = it.value();

            if (docs.size() < 2)
            {
                continue;
            }

            const CandidateDocument first = docs.first();

            for (int i = 1; i < docs.size(); ++i)
            {
                Issue issue;
                issue.dependencyVLNV = first.vlnv;
                issue.expectedDocumentType = first.documentType;
                issue.actualDocumentType = docs.at(i).documentType;

                for (const CandidateDocument& candidate : docs)
                {
                    issue.candidatePaths.append(candidate.path);
                    issue.candidateSha256Values.append(candidate.sha256);
                }

                issue.actualPath = docs.at(i).path;

                if (docs.at(i).documentType != first.documentType)
                {
                    issue.classification = WrongDocumentType;

                    result->wrongDocumentTypes.append(issue);
                }
                else if (docs.at(i).sha256 != first.sha256)
                {
                    issue.classification = SameVlnvDifferentContent;

                    result->conflicts.append(issue);
                }
            }
        }
    }

    void ProjectLibraryDependencyCompletenessEvaluator::evaluateComponentDependenciesFromCandidates(
        const QSharedPointer<const AL_IPXACTModels::Component>& component,
        const CandidateMap& candidates,
        Result* result) const
    {
        if (component.isNull() || component->getBusInterfaces().isNull())
        {
            return;
        }

        for (const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface : *component->getBusInterfaces())
        {
            if (busInterface.isNull())
            {
                continue;
            }

            const VLNV sourceComponentVLNV = component->getVlnv();
            const QString sourceBusInterfaceName = busInterface->name().trimmed();
            const VLNV busType = busInterface->getBusType();

            if (busType.isValid())
            {
                evaluateBusInterfaceDependency(
                    sourceComponentVLNV,
                    sourceBusInterfaceName,
                    busType,
                    VLNV::BUSDEFINITION,
                    candidates,
                    result);
            }

            if (!busInterface->getAbstractionTypes().isNull())
            {
                for (const QSharedPointer<AL_IPXACTModels::AbstractionType>& abstraction : *busInterface->getAbstractionTypes())
                {
                    if (abstraction.isNull() ||
                        abstraction->getAbstractionRef().isNull() ||
                        !abstraction->getAbstractionRef()->isValid())
                    {
                        continue;
                    }

                    evaluateBusInterfaceDependency(
                        sourceComponentVLNV,
                        sourceBusInterfaceName,
                        *abstraction->getAbstractionRef().data(),
                        VLNV::ABSTRACTIONDEFINITION,
                        candidates,
                        result);
                }
            }
        }
    }

    void ProjectLibraryDependencyCompletenessEvaluator::evaluateBusInterfaceDependency(
        const VLNV& sourceComponentVLNV,
        const QString& sourceBusInterfaceName,
        const VLNV& dependencyVLNV,
        VLNV::IPXactType expectedType,
        const CandidateMap& candidates,
        Result* result) const
    {
        if (result == nullptr || !dependencyVLNV.isValid())
        {
            return;
        }

        Issue issue;
        issue.dependencyVLNV = dependencyVLNV;
        issue.expectedDocumentType = expectedType;
        issue.sourceComponentVLNV = sourceComponentVLNV;
        issue.sourceBusInterfaceName = sourceBusInterfaceName.trimmed();

        const QVector<CandidateDocument> docs = candidates.value(dependencyKey(dependencyVLNV));

        if (docs.isEmpty())
        {
            issue.classification = Missing;

            appendIssueForClassification(issue, result);

            return;
        }

        const CandidateDocument doc = docs.first();

        issue.actualPath = doc.path;
        issue.actualDocumentType = doc.documentType;
        issue.candidatePaths.append(doc.path);
        issue.candidateSha256Values.append(doc.sha256);

        if (!doc.readable)
        {
            issue.classification = Unreadable;

            appendIssueForClassification(issue, result);

            return;
        }

        if (doc.documentType != expectedType)
        {
            issue.classification = WrongDocumentType;

            appendIssueForClassification(issue, result);

            return;
        }

        issue.classification = ExactMatch;
    }

    void ProjectLibraryDependencyCompletenessEvaluator::appendIssueForClassification(const Issue& issue, Result* result) const
    {
        if (result == nullptr)
        {
            return;
        }

        if (issue.classification == Missing)
        {
            if (issue.expectedDocumentType == VLNV::BUSDEFINITION)
            {
                result->missingBusDefinitions.append(issue);
            }
            else if (issue.expectedDocumentType == VLNV::ABSTRACTIONDEFINITION)
            {
                result->missingAbstractionDefinitions.append(issue);
            }

            return;
        }

        if (issue.classification == Unreadable)
        {
            result->unreadableDocuments.append(issue);
        }
        else if (issue.classification == WrongDocumentType)
        {
            result->wrongDocumentTypes.append(issue);
        }
        else if (issue.classification == SameVlnvDifferentContent)
        {
            result->conflicts.append(issue);
        }
    }

    void ProjectLibraryDependencyCompletenessEvaluator::sortAndDeduplicate(Result* result) const
    {
        if (result == nullptr)
        {
            return;
        }

        auto sortIssues =
            [](QVector<Issue>* issues)
            {
                if (issues == nullptr)
                {
                    return;
                }

                std::sort(issues->begin(),
                    issues->end(),
                    [](const Issue& left, const Issue& right)
                    {
                        return issueSortKey(left) < issueSortKey(right);
                    });

                QVector<Issue> unique;

                for (const Issue& issue : *issues)
                {
                    appendUniqueIssue(&unique, issue);
                }

                *issues = unique;
            };

        sortIssues(&result->missingBusDefinitions);
        sortIssues(&result->missingAbstractionDefinitions);
        sortIssues(&result->conflicts);
        sortIssues(&result->unreadableDocuments);
        sortIssues(&result->wrongDocumentTypes);
    }
}
