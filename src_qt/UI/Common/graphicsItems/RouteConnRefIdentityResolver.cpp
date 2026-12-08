#include <UI/BuildOptions.h>

#include <UI/Common/graphicsItems/RouteConnRefIdentityResolver.h>

#include <QSet>
#include <QStringList>



namespace AL_UI
{
    namespace
    {
        RouteConnRefEndpointIdentity normalizedEndpoint(const RouteConnRefEndpointIdentity& endpoint)
        {
            RouteConnRefEndpointIdentity normalized = endpoint;
            normalized.componentInstanceId = endpoint.componentInstanceId.trimmed();
            normalized.endpointId = endpoint.endpointId.trimmed();

            if (normalized.ownerKind == RouteConnRefEndpointIdentity::Ownerless)
            {
                normalized.componentInstanceId.clear();
            }
            
            return normalized;
        }

        QString ownerKindText(RouteConnRefEndpointIdentity::OwnerKind kind)
        {
            return kind == RouteConnRefEndpointIdentity::ComponentOwner
                ? QStringLiteral("component")
                : QStringLiteral("ownerless");
        }
    }

    QString RouteConnRefIdentityResolver::createOfficialConnRef(
        const RouteConnRefEndpointIdentity& start,
        const RouteConnRefEndpointIdentity& end,
        RouteConnRefEndpointPair* effectivePair)
    {
        RouteConnRefEndpointIdentity effectiveStart = normalizedEndpoint(start);
        RouteConnRefEndpointIdentity effectiveEnd = normalizedEndpoint(end);

        if (effectiveStart.ownerKind == RouteConnRefEndpointIdentity::Ownerless &&
            effectiveEnd.ownerKind == RouteConnRefEndpointIdentity::ComponentOwner)
        {
            qSwap(effectiveStart, effectiveEnd);
        }

        if (effectivePair != nullptr)
        {
            effectivePair->source = effectiveStart;
            effectivePair->target = effectiveEnd;
        }

        return endpointToken(effectiveStart) + QStringLiteral("_to_") + endpointToken(effectiveEnd);
    }

    RouteConnRefIdentityResolver::Lookup RouteConnRefIdentityResolver::buildLookup(const QList<RouteConnRefEndpointIdentity>& endpoints)
    {
        Lookup lookup;
        QHash<QString, QSet<QString> > seenPairsByConnRef;

        QList<RouteConnRefEndpointIdentity> validEndpoints;
        validEndpoints.reserve(endpoints.size());

        for (const RouteConnRefEndpointIdentity& endpoint : endpoints)
        {
            const RouteConnRefEndpointIdentity normalized = normalizedEndpoint(endpoint);
        
            if (endpointIsValid(normalized))
            {
                validEndpoints.append(normalized);
            }
        }

        for (int sourceIndex = 0; sourceIndex < validEndpoints.size(); ++sourceIndex)
        {
            for (int targetIndex = 0; targetIndex < validEndpoints.size(); ++targetIndex)
            {
                if (sourceIndex == targetIndex)
                {
                    continue;
                }

                RouteConnRefEndpointPair pair;
            
                const QString connRef = createOfficialConnRef(
                    validEndpoints.at(sourceIndex),
                    validEndpoints.at(targetIndex),
                    &pair);
                
                pair.generatedConnRef = connRef;

                const QString identityKey = pairIdentityKey(pair);
                
                if (seenPairsByConnRef[connRef].contains(identityKey))
                {
                    continue;
                }

                seenPairsByConnRef[connRef].insert(identityKey);
                lookup[connRef].append(pair);
            }
        }

        return lookup;
    }

    RouteConnRefResolution RouteConnRefIdentityResolver::resolve(const QString& connRef, const Lookup& lookup)
    {
        RouteConnRefResolution resolution;
        const QString normalizedConnRef = connRef.trimmed();

        if (normalizedConnRef.isEmpty())
        {
            resolution.failureReason = QStringLiteral("empty_connref");

            return resolution;
        }

        const QList<RouteConnRefEndpointPair> candidates = lookup.value(normalizedConnRef);
        resolution.candidates = candidates;

        if (candidates.isEmpty())
        {
            resolution.failureReason = QStringLiteral("no_exact_generated_match");

            return resolution;
        }
        if (candidates.size() > 1)
        {
            resolution.ambiguous = true;
            resolution.failureReason = QStringLiteral("multiple_exact_generated_matches");

            return resolution;
        }

        resolution.valid = true;
        resolution.failureReason.clear();
        
        return resolution;
    }

    bool RouteConnRefIdentityResolver::pairReferencesComponent(const RouteConnRefEndpointPair& pair, const QString& componentInstanceId)
    {
        const QString normalizedComponentInstanceId = componentInstanceId.trimmed();

        if (normalizedComponentInstanceId.isEmpty())
        {
            return false;
        }

        return (pair.source.ownerKind == RouteConnRefEndpointIdentity::ComponentOwner &&
            pair.source.componentInstanceId == normalizedComponentInstanceId) ||
            (pair.target.ownerKind == RouteConnRefEndpointIdentity::ComponentOwner &&
                pair.target.componentInstanceId == normalizedComponentInstanceId);
    }

    bool RouteConnRefIdentityResolver::endpointIsValid(const RouteConnRefEndpointIdentity& endpoint)
    {
        if (endpoint.endpointId.trimmed().isEmpty())
        {
            return false;
        }

        if (endpoint.ownerKind == RouteConnRefEndpointIdentity::ComponentOwner)
        {
            return !endpoint.componentInstanceId.trimmed().isEmpty();
        }

        return true;
    }

    QString RouteConnRefIdentityResolver::endpointToken(const RouteConnRefEndpointIdentity& endpoint)
    {
        if (endpoint.ownerKind == RouteConnRefEndpointIdentity::ComponentOwner)
        {
            return endpoint.componentInstanceId + QStringLiteral("_") + endpoint.endpointId;
        }

        return endpoint.endpointId;
    }

    QString RouteConnRefIdentityResolver::pairIdentityKey(const RouteConnRefEndpointPair& pair)
    {
        const auto endpointKey = [](const RouteConnRefEndpointIdentity& endpoint) {
            return QStringLiteral("%1:%2:%3")
                .arg(ownerKindText(endpoint.ownerKind),
                    endpoint.componentInstanceId,
                    endpoint.endpointId);
            };

        return endpointKey(pair.source) + QStringLiteral("->") + endpointKey(pair.target);
    }
}
