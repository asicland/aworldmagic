#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicConnectionPairValidator.h>



namespace AL_UI
{
    namespace
    {
        bool awmValidatorNameLooksClockLike(const QString& name)
        {
            const QString normalized = name.trimmed().toLower();

            if (normalized.isEmpty())
            {
                return false;
            }

            return normalized.contains(QStringLiteral("clock")) || normalized.contains(QStringLiteral("clk"));
        }

        bool awmValidatorNameLooksResetLike(const QString& name)
        {
            const QString normalized = name.trimmed().toLower();

            if (normalized.isEmpty())
            {
                return false;
            }

            return normalized.contains(QStringLiteral("reset")) || normalized.contains(QStringLiteral("rst"));
        }

        //bool awmValidatorIsTopIoClock(const SchematicEndpointIdentity& endpoint)
        //{
        //    return endpoint.isTopIo() &&
        //        endpoint.ownerBlockType() == SchematicEndpointIdentity::OwnerBlockTopIo &&
        //        endpoint.portId().trimmed().compare(QStringLiteral("sys_clk"), Qt::CaseInsensitive) == 0;
        //}

        //bool awmValidatorIsTopIoReset(const SchematicEndpointIdentity& endpoint)
        //{
        //    return endpoint.isTopIo() &&
        //        endpoint.ownerBlockType() == SchematicEndpointIdentity::OwnerBlockTopIo &&
        //        endpoint.portId().trimmed().compare(QStringLiteral("sys_rst_n"), Qt::CaseInsensitive) == 0;
        //}

        bool awmValidatorIsTopIoClock(const SchematicEndpointIdentity& endpoint)
        {
            if (!endpoint.isTopIo() || endpoint.ownerBlockType() != SchematicEndpointIdentity::OwnerBlockTopIo)
            {
                return false;
            }

            const QString name = endpoint.portId().trimmed().toLower();

            if (name.isEmpty())
            {
                return false;
            }

            const bool clockLike =
                name.contains(QStringLiteral("clock")) ||
                name.contains(QStringLiteral("clk"));

            const bool resetLike =
                name.contains(QStringLiteral("reset")) ||
                name.contains(QStringLiteral("rst"));

            return clockLike && !resetLike;
        }

        bool awmValidatorIsTopIoReset(const SchematicEndpointIdentity& endpoint)
        {
            if (!endpoint.isTopIo() || endpoint.ownerBlockType() != SchematicEndpointIdentity::OwnerBlockTopIo)
            {
                return false;
            }

            const QString name = endpoint.portId().trimmed().toLower();

            if (name.isEmpty())
            {
                return false;
            }

            const bool clockLike =
                name.contains(QStringLiteral("clock")) ||
                name.contains(QStringLiteral("clk"));

            const bool resetLike =
                name.contains(QStringLiteral("reset")) ||
                name.contains(QStringLiteral("rst"));

            return resetLike && !clockLike;
        }
    }

    SchematicConnectionPairValidator::SchematicConnectionPairValidator()
        : directionRule_()
    {

    }

    //SchematicConnectionPairValidator::ValidationResult SchematicConnectionPairValidator::validate(const ValidationContext& context) const
    //{
    //    if (!hasCompleteContext(context))
    //    {
    //        return ResultInvalid;
    //    }

    //    if (!passesPairIdentityRule(context))
    //    {
    //        return ResultInvalid;
    //    }

    //    const bool endpointATopIo = context.endpointA.isTopIo();
    //    const bool endpointBTopIo = context.endpointB.isTopIo();

    //    if (endpointATopIo != endpointBTopIo)
    //    {
    //        const SchematicEndpointIdentity& topIo =
    //            endpointATopIo
    //            ? context.endpointA
    //            : context.endpointB;

    //        const SchematicEndpointIdentity& component =
    //            endpointATopIo
    //            ? context.endpointB
    //            : context.endpointA;


    //        if (topIo.ownerBlockType() != SchematicEndpointIdentity::OwnerBlockTopIo)
    //        {
    //            return ResultInvalid;
    //        }

    //        if (component.ownerBlockType() != SchematicEndpointIdentity::OwnerBlockComponent)
    //        {
    //            return ResultInvalid;
    //        }

    //        if (topIo.mode() != component.mode())
    //        {
    //            return ResultInvalid;
    //        }

    //        if (topIo.direction() != component.direction())
    //        {
    //            if (topIo.direction() != SchematicEndpointIdentity::DirectionInOut &&
    //                component.direction() != SchematicEndpointIdentity::DirectionInOut)
    //            {
    //                return ResultInvalid;
    //            }
    //        }

    //        return ResultValid;
    //    }

    //    if (!directionRule_.isDirectionPairValid(context.endpointA, context.endpointB))
    //    {
    //        return ResultInvalid;
    //    }

    //    if (!passesModeRule(context))
    //    {
    //        return ResultInvalid;
    //    }

    //    if (!passesTopIoRule(context))
    //    {
    //        return ResultInvalid;
    //    }

    //    return ResultValid;
    //}

    SchematicConnectionPairValidator::ValidationResult SchematicConnectionPairValidator::validate(const ValidationContext& context) const
    {
        return validationReason(context) == ReasonNone ? ResultValid : ResultInvalid;
    }

    SchematicConnectionPairValidator::ValidationReason SchematicConnectionPairValidator::validationReason(const ValidationContext& context) const
    {
        if (!hasCompleteContext(context))
        {
            return ReasonIncompleteEndpoint;
        }

        if (context.endpointA.isSameEndpointAs(context.endpointB))
        {
            return ReasonSameEndpoint;
        }

        if (context.endpointA.ownerBlockId() == context.endpointB.ownerBlockId())
        {
            return ReasonSameBlock;
        }

        if (!context.busDefVLNVA.isValid() || !context.busDefVLNVB.isValid())
        {
            return ReasonIoTypeMismatch;
        }

        if (!(context.busDefVLNVA == context.busDefVLNVB))
        {
            return ReasonIoTypeMismatch;
        }

        const bool endpointATopIo = context.endpointA.isTopIo();
        const bool endpointBTopIo = context.endpointB.isTopIo();

        if (endpointATopIo != endpointBTopIo)
        {
            const SchematicEndpointIdentity& topIo =
                endpointATopIo
                ? context.endpointA
                : context.endpointB;

            const SchematicEndpointIdentity& component =
                endpointATopIo
                ? context.endpointB
                : context.endpointA;

            if (topIo.ownerBlockType() != SchematicEndpointIdentity::OwnerBlockTopIo)
            {
                return ReasonTopIoOwnerInvalid;
            }

            if (component.ownerBlockType() != SchematicEndpointIdentity::OwnerBlockComponent)
            {
                return ReasonComponentOwnerInvalid;
            }

            if (topIo.mode() != component.mode())
            {
                return ReasonModeMismatch;
            }

            if (topIo.direction() != component.direction())
            {
                if (topIo.direction() != SchematicEndpointIdentity::DirectionInOut &&
                    component.direction() != SchematicEndpointIdentity::DirectionInOut)
                {
                    return ReasonDirectionMismatch;
                }
            }

            return ReasonNone;
        }

        if (!directionRule_.isDirectionPairValid(context.endpointA, context.endpointB))
        {
            return ReasonDirectionMismatch;
        }

        if (!passesModeRule(context))
        {
            return ReasonInvalidModePair;
        }

        if (!passesTopIoRule(context))
        {
            return ReasonTopIoPairInvalid;
        }

        return ReasonNone;
    }

    QString SchematicConnectionPairValidator::validationReasonText(ValidationReason reason) const
    {
        switch (reason)
        {
        case ReasonNone:
            return QString();

        case ReasonIncompleteEndpoint:
            return QStringLiteral("One or both endpoints are incomplete.");

        case ReasonSameEndpoint:
            return QStringLiteral("The same endpoint cannot be connected to itself.");

        case ReasonSameBlock:
            return QStringLiteral("Endpoints in the same block cannot be connected.");

        case ReasonTopIoOwnerInvalid:
            return QStringLiteral("The selected Top I/O endpoint is invalid.");

        case ReasonComponentOwnerInvalid:
            return QStringLiteral("The selected component endpoint is invalid.");

        case ReasonModeMismatch:
            return QStringLiteral("The I/O modes do not match.");

        case ReasonInvalidModePair:
            return QStringLiteral("The selected I/O modes cannot be connected.");

        case ReasonDirectionMismatch:
            return QStringLiteral("The endpoint directions cannot be connected.");

        case ReasonIoTypeMismatch:
            return QStringLiteral("The I/O types do not match.");

        case ReasonTopIoPairInvalid:
            return QStringLiteral("The selected endpoints do not form a valid Top I/O connection.");

        default:
            return QStringLiteral("Connection pair is invalid.");
        }
    }

    bool SchematicConnectionPairValidator::isValid(const ValidationContext& context) const
    {
        return validate(context) == ResultValid;
    }

    bool SchematicConnectionPairValidator::hasCompleteContext(const ValidationContext& context) const
    {
        return context.endpointA.isComplete() && context.endpointB.isComplete();
    }

    bool SchematicConnectionPairValidator::passesPairIdentityRule(const ValidationContext& context) const
    {
        if (context.endpointA.isSameEndpointAs(context.endpointB))
        {
            return false;
        }

        if (context.endpointA.ownerBlockId() == context.endpointB.ownerBlockId())
        {
            return false;
        }

        return true;
    }

    bool SchematicConnectionPairValidator::passesControlledTopIoClockResetRule(const ValidationContext& context) const
    {
        const bool endpointATopIo = context.endpointA.isTopIo();
        const bool endpointBTopIo = context.endpointB.isTopIo();

        if (endpointATopIo == endpointBTopIo)
        {
            return false;
        }

        const SchematicEndpointIdentity& topIo = endpointATopIo ? context.endpointA : context.endpointB;
        const SchematicEndpointIdentity& component = endpointATopIo ? context.endpointB : context.endpointA;

        if (component.ownerBlockType() != SchematicEndpointIdentity::OwnerBlockComponent)
        {
            return false;
        }

        const bool topClock = awmValidatorIsTopIoClock(topIo);
        const bool topReset = awmValidatorIsTopIoReset(topIo);

        if (!topClock && !topReset)
        {
            return false;
        }

        if (topClock)
        {
            return awmValidatorNameLooksClockLike(component.portId()) && !awmValidatorNameLooksResetLike(component.portId());
        }

        return awmValidatorNameLooksResetLike(component.portId()) && !awmValidatorNameLooksClockLike(component.portId());
    }

    bool SchematicConnectionPairValidator::passesModeRule(const ValidationContext& context) const
    {
        const SchematicEndpointIdentity::Mode modeA = context.endpointA.mode();
        const SchematicEndpointIdentity::Mode modeB = context.endpointB.mode();

        if (modeA == SchematicEndpointIdentity::ModeUnknown || modeB == SchematicEndpointIdentity::ModeUnknown)
        {
            return false;
        }

        if (modeA == SchematicEndpointIdentity::ModeSystem && modeB == SchematicEndpointIdentity::ModeSystem)
        {
            return true;
        }

        if (modeA == SchematicEndpointIdentity::ModeSystem || modeB == SchematicEndpointIdentity::ModeSystem)
        {
            return false;
        }

        if ((modeA == SchematicEndpointIdentity::ModeMaster && modeB == SchematicEndpointIdentity::ModeSlave)
            || (modeA == SchematicEndpointIdentity::ModeSlave && modeB == SchematicEndpointIdentity::ModeMaster))
        {
            return true;
        }

        return false;
    }

    bool SchematicConnectionPairValidator::passesTopIoRule(const ValidationContext& context) const
    {
        const bool endpointATopIo = context.endpointA.isTopIo();
        const bool endpointBTopIo = context.endpointB.isTopIo();

        if (endpointATopIo && endpointBTopIo)
        {
            return false;
        }

        if (endpointATopIo && context.endpointA.ownerBlockType() != SchematicEndpointIdentity::OwnerBlockTopIo)
        {
            return false;
        }

        if (endpointBTopIo && context.endpointB.ownerBlockType() != SchematicEndpointIdentity::OwnerBlockTopIo)
        {
            return false;
        }

        if (!endpointATopIo && context.endpointA.ownerBlockType() == SchematicEndpointIdentity::OwnerBlockTopIo)
        {
            return false;
        }

        if (!endpointBTopIo && context.endpointB.ownerBlockType() == SchematicEndpointIdentity::OwnerBlockTopIo)
        {
            return false;
        }

        return true;
    }

    bool SchematicConnectionPairValidator::passesTopIoComponentSameInterfaceRule(const ValidationContext& context) const
    {
        const bool endpointATopIo = context.endpointA.isTopIo();
        const bool endpointBTopIo = context.endpointB.isTopIo();

        if (endpointATopIo == endpointBTopIo)
        {
            return false;
        }

        const SchematicEndpointIdentity& topIo = endpointATopIo ? context.endpointA : context.endpointB;
        const SchematicEndpointIdentity& component = endpointATopIo ? context.endpointB : context.endpointA;

        if (topIo.ownerBlockType() != SchematicEndpointIdentity::OwnerBlockTopIo)
        {
            return false;
        }

        if (component.ownerBlockType() != SchematicEndpointIdentity::OwnerBlockComponent)
        {
            return false;
        }

        if (topIo.mode() != component.mode())
        {
            return false;
        }

        const SchematicEndpointIdentity::Direction topIoDirection = topIo.direction();
        const SchematicEndpointIdentity::Direction componentDirection = component.direction();

        if (topIoDirection == SchematicEndpointIdentity::DirectionUnknown ||
            componentDirection == SchematicEndpointIdentity::DirectionUnknown)
        {
            return false;
        }

        if (topIoDirection == componentDirection)
        {
            return true;
        }

        if (topIoDirection == SchematicEndpointIdentity::DirectionInOut ||
            componentDirection == SchematicEndpointIdentity::DirectionInOut)
        {
            return true;
        }

        return false;
    }
}
