#pragma once



#include <UI/SchematicEditor/SchematicConnectionDirectionRule.h>
#include <UI/SchematicEditor/SchematicEndpointIdentity.h>



namespace AL_UI
{
    class SchematicConnectionPairValidator
    {
    public:
        enum ValidationResult
        {
            ResultInvalid,
            ResultValid
        };

        enum ValidationReason
        {
            ReasonNone,

            ReasonIncompleteEndpoint,
            ReasonSameEndpoint,
            ReasonSameBlock,

            ReasonTopIoOwnerInvalid,
            ReasonComponentOwnerInvalid,

            ReasonModeMismatch,
            ReasonInvalidModePair,
            ReasonDirectionMismatch,

            ReasonIoTypeMismatch,

            ReasonTopIoPairInvalid,
            ReasonTopIoDirectionInvalid
        };

        struct ValidationContext
        {
            SchematicEndpointIdentity endpointA;
            SchematicEndpointIdentity endpointB;

            VLNV busDefVLNVA;
            VLNV busDefVLNVB;
        };

        SchematicConnectionPairValidator();

        ValidationResult validate(const ValidationContext& context) const;
        
        ValidationReason validationReason(const ValidationContext& context) const;

        QString validationReasonText(ValidationReason reason) const;

        bool isValid(const ValidationContext& context) const;

    private:
        bool hasCompleteContext(const ValidationContext& context) const;
        bool passesPairIdentityRule(const ValidationContext& context) const;
        bool passesModeRule(const ValidationContext& context) const;
        bool passesTopIoRule(const ValidationContext& context) const;
        bool passesControlledTopIoClockResetRule(const ValidationContext& context) const;

        bool passesTopIoComponentSameInterfaceRule(const ValidationContext& context) const;

    private:
        SchematicConnectionDirectionRule directionRule_;
    };
}



