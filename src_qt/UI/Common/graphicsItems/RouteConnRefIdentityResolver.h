#pragma once



#include <UI/BuildOptionsH.h>

#include <QHash>
#include <QList>
#include <QString>



namespace AL_UI
{
    struct RouteConnRefEndpointIdentity
    {
        enum OwnerKind
        {
            ComponentOwner,
            Ownerless
        };

        OwnerKind ownerKind = Ownerless;
        QString componentInstanceId;
        QString endpointId;
    };

    struct RouteConnRefEndpointPair
    {
        RouteConnRefEndpointIdentity source;
        RouteConnRefEndpointIdentity target;
        QString generatedConnRef;
    };

    struct RouteConnRefResolution
    {
        bool valid = false;
        bool ambiguous = false;
        QList<RouteConnRefEndpointPair> candidates;
        QString failureReason;
    };

    class RouteConnRefIdentityResolver
    {
    public:
        typedef QHash<QString, QList<RouteConnRefEndpointPair> > Lookup;

        static QString createOfficialConnRef(
            const RouteConnRefEndpointIdentity& start,
            const RouteConnRefEndpointIdentity& end,
            RouteConnRefEndpointPair* effectivePair = nullptr);

        static Lookup buildLookup(const QList<RouteConnRefEndpointIdentity>& endpoints);
        static RouteConnRefResolution resolve(const QString& connRef, const Lookup& lookup);
        static bool pairReferencesComponent(const RouteConnRefEndpointPair& pair, const QString& componentInstanceId);

    private:
        static bool endpointIsValid(const RouteConnRefEndpointIdentity& endpoint);
        static QString endpointToken(const RouteConnRefEndpointIdentity& endpoint);
        static QString pairIdentityKey(const RouteConnRefEndpointPair& pair);
    };
}



