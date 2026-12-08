//-----------------------------------------------------------------------------
// File: ProjectLibraryDependencyCompletenessEvaluator.h
//-----------------------------------------------------------------------------
// Project: AWM
//
// Description:
// Read-only project library dependency completeness checks.
//-----------------------------------------------------------------------------

#pragma once



#include <AL_Comm/VLNV.h>

#include <QList>
#include <QMap>
#include <QSharedPointer>
#include <QString>
#include <QStringList>
#include <QVector>



class BusInterface;
class Component;
class LibraryInterface;


namespace AL_AwmApi
{
    class AL_AWMAPI_EXPORT ProjectLibraryDependencyCompletenessEvaluator
    {
    public:
        enum Classification
        {
            Missing,
            ExactMatch,
            SameVlnvDifferentContent,
            Unreadable,
            WrongDocumentType
        };

        struct CandidateDocument
        {
            VLNV vlnv;
            QString path;
            QString sha256;
            VLNV::IPXactType documentType = VLNV::INVALID;
            bool readable = false;
        };

        struct Issue
        {
            VLNV dependencyVLNV;
            VLNV::IPXactType expectedDocumentType = VLNV::INVALID;
            VLNV::IPXactType actualDocumentType = VLNV::INVALID;
            QString actualPath;
            QStringList candidatePaths;
            QStringList candidateSha256Values;
            Classification classification = Missing;
            VLNV sourceComponentVLNV;
            QString sourceBusInterfaceName;
        };

        struct AL_AWMAPI_EXPORT Result
        {
            bool complete = true;
            QVector<Issue> missingBusDefinitions;
            QVector<Issue> missingAbstractionDefinitions;
            QVector<Issue> conflicts;
            QVector<Issue> unreadableDocuments;
            QVector<Issue> wrongDocumentTypes;

            bool hasBlockingIssues() const;
            QString summaryText() const;
        };

        Result evaluateProjectRoots(const QStringList& projectRoots) const;

        Result evaluateComponent(AL_KactusAPI::LibraryInterface * library,
            const VLNV& componentVLNV) const;

        Result evaluateComponentModel(AL_KactusAPI::LibraryInterface* library,
            const VLNV& componentVLNV,
            QSharedPointer<const AL_IPXACTModels::Component> component) const;

        Result evaluateBusInterface(AL_KactusAPI::LibraryInterface* library,
            const VLNV& componentVLNV,
            const QString& busInterfaceName) const;

        Result evaluateBusInterfaceModel(
            AL_KactusAPI::LibraryInterface* dependencyAuthority,
            const VLNV& componentVLNV,
            const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface) const;

        static QString classificationName(Classification classification);
        static QString expectedTypeName(VLNV::IPXactType type);
        static QString sha256ForFile(const QString& filePath, bool* readable = nullptr);

    private:
        using CandidateMap = QMap<QString, QVector<CandidateDocument> >;

        CandidateMap scanProjectRoots(const QStringList& projectRoots, Result* result) const;
        QVector<CandidateDocument> scanLibraryRoot(const QString& projectRoot, Result* result) const;
        void evaluateCandidateConflicts(const CandidateMap& candidates, Result* result) const;
        void evaluateComponentDependenciesFromCandidates(
            const QSharedPointer<const AL_IPXACTModels::Component>& component,
            const CandidateMap& candidates,
            Result* result) const;
        void evaluateBusInterfaceDependency(
            const VLNV& sourceComponentVLNV,
            const QString& sourceBusInterfaceName,
            const VLNV& dependencyVLNV,
            VLNV::IPXactType expectedType,
            const CandidateMap& candidates,
            Result* result) const;
        void appendIssueForClassification(const Issue& issue, Result* result) const;
        void sortAndDeduplicate(Result* result) const;
    };
}



