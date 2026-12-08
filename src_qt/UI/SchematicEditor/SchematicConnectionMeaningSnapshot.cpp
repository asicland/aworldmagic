#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include <UI/SchematicEditor/SchematicConnectionMeaningSnapshot.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase3Snapshot, "phase3.snapshot")

    SchematicConnectionMeaningSnapshot::SchematicConnectionMeaningSnapshot()
        : startBinding()
        , endBinding()
        , resolvedBusDefVLNV()
        , resolvedAbsDefVLNV()
        , meaningResolved(false)
    {

    }

    SchematicConnectionMeaningSnapshot SchematicConnectionMeaningSnapshot::fromCreatedConnectionBindings(
        const SchematicConnectorInterfaceBinding& start,
        const SchematicConnectorInterfaceBinding& end)
    {
        return fromCreatedConnectionBindingsWithInstrumentation(start, end, true, false);
    }

    SchematicConnectionMeaningSnapshot SchematicConnectionMeaningSnapshot::fromCreatedConnectionBindingsWithInstrumentation(
        const SchematicConnectorInterfaceBinding& start,
        const SchematicConnectorInterfaceBinding& end,
        bool isAfterValidationPass,
        bool isPreview)
    {
        SchematicConnectionMeaningSnapshot snapshot;
        snapshot.startBinding = start;
        snapshot.endBinding = end;

        if (!isAfterValidationPass || isPreview)
        {
            //qCritical(lcPhase3Snapshot) << "[PHASE3][ERROR]"
            //    << "type=SnapshotTimingViolation";

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::DesignDiagram_General,
                ELogType::Exception,
                QStringLiteral("Fatal failure while binding Connection. Snapeshot timeing violation.")); // DEV FEATURE

            snapshot.meaningResolved = false;

            return snapshot;
        }

        if (!start.isComplete() || !end.isComplete())
        {
            //qCritical(lcPhase3Snapshot) << "[PHASE3][ERROR]"
            //    << "type=IncompleteMetadata"
            //    << "start=" << start.interfacePath
            //    << "end=" << end.interfacePath;

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::DesignDiagram_General,
                ELogType::Exception,
                QStringLiteral("Fatal failure while binding Connection. Incomplete metadata.")); // DEV FEATURE

            snapshot.meaningResolved = false;

            return snapshot;
        }

        if (!(start.busDefVLNV == end.busDefVLNV) || !(start.absDefVLNV == end.absDefVLNV))
        {
            snapshot.meaningResolved = false;

            //qInfo(lcPhase3Snapshot) << "[PHASE3][SNAPSHOT]"
            //    << "start=" << start.interfacePath
            //    << "end=" << end.interfacePath
            //    << "busDefVLNV=" << QString()
            //    << "absDefVLNV=" << QString()
            //    << "meaningResolved=" << snapshot.meaningResolved;

            return snapshot;
        }

        snapshot.resolvedBusDefVLNV = start.busDefVLNV;
        snapshot.resolvedAbsDefVLNV = start.absDefVLNV;
        snapshot.meaningResolved = true;

        //qInfo(lcPhase3Snapshot) << "[PHASE3][SNAPSHOT]"
        //    << "start=" << start.interfacePath
        //    << "end=" << end.interfacePath
        //    << "busDefVLNV=" << snapshot.resolvedBusDefVLNV.toString()
        //    << "absDefVLNV=" << snapshot.resolvedAbsDefVLNV.toString()
        //    << "meaningResolved=" << snapshot.meaningResolved;

        return snapshot;
    }

    bool SchematicConnectionMeaningSnapshot::isMeaningResolved() const
    {
        return meaningResolved && resolvedBusDefVLNV.isValid() && resolvedAbsDefVLNV.isValid();
    }
}