#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/Phase4SelectionAuthorityProbe.h>

#include <UI/SchematicEditor/SchematicSelectionAuthority.h>
#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>



namespace AL_UI
{
    static bool expect(bool condition, const char* label)
    {
        qInfo() << "[PHASE4][TEST]" << label << (condition ? "PASS" : "FAIL");

        return condition;
    }

    int main(int argc, char** argv)
    {
        QCoreApplication app(argc, argv);

        SchematicSelectionAuthority authority;

        const SchematicSelectionTargetRef c1 = SchematicSelectionTargetRef::fromComponentBlock(QStringLiteral("component_a"));
        const SchematicSelectionTargetRef c2 = SchematicSelectionTargetRef::fromComponentBlock(QStringLiteral("component_b"));
        const SchematicSelectionTargetRef p1 = SchematicSelectionTargetRef::fromPort(QStringLiteral("component_a"), QStringLiteral("clk"), QStringLiteral("if/clk"));

        bool ok = true;

        authority.requestProgrammaticSelection(c1, false);
        authority.commitSelection();

        ok &= expect(authority.committedSelection().size() == 1 && authority.primarySelection() == c1, "single selection + primary");

        authority.requestProgrammaticSelection(c2, true);
        authority.commitSelection();

        ok &= expect(authority.committedSelection().size() == 2 && authority.primarySelection() == c1, "same-type multi selection");

        authority.requestProgrammaticSelection(p1, true);
        authority.commitSelection();

        ok &= expect(authority.committedSelection().size() == 2 && authority.primarySelection() == c1, "mixed-type reject no-op");

        authority.requestClearSelection();
        authority.commitSelection();

        ok &= expect(authority.committedSelection().isEmpty() && !authority.hasPrimarySelection(), "clear selection");

        authority.requestProgrammaticSelection(c1, false);

        ok &= expect(authority.committedSelection().isEmpty(), "candidate not externally reflected before commit");

        authority.commitSelection();

        ok &= expect(authority.committedSelection().size() == 1, "commit reflects candidate");

        const SchematicSelectionTargetRef invalidPort = SchematicSelectionTargetRef::fromPort(QStringLiteral("component_a"), QStringLiteral("clk"), QString());
        
        authority.requestProgrammaticSelection(invalidPort, false);
        authority.commitSelection();
        
        ok &= expect(authority.committedSelection().size() == 1 && authority.primarySelection() == c1, "invalid ref reject no-op");

        const SchematicSelectionTargetRef cIdentity = SchematicSelectionTargetRef::fromComponentBlock(QStringLiteral("component_identity"));
        
        ok &= expect(cIdentity.isValid() &&
            cIdentity.kind() == SchematicSelectableKind::ComponentBlock &&
            cIdentity.componentInstanceId() == QStringLiteral("component_identity") &&
            cIdentity.canonicalId() == QStringLiteral("component_identity"),
            "Component identity PASS");

        const SchematicSelectionTargetRef pIdentity = SchematicSelectionTargetRef::fromPort(QStringLiteral("component_identity"),
            QStringLiteral("connector_a"),
            QStringLiteral("bus/if0"));
        
        ok &= expect(pIdentity.isValid() &&
            pIdentity.kind() == SchematicSelectableKind::Port &&
            pIdentity.componentInstanceId() == QStringLiteral("component_identity") &&
            pIdentity.connectorId() == QStringLiteral("connector_a") &&
            pIdentity.interfacePath() == QStringLiteral("bus/if0") &&
            pIdentity.canonicalId() == QStringLiteral("component_identity::connector_a::bus/if0"),
            "Port composite identity PASS");

        const SchematicSelectionTargetRef wIdentity = SchematicSelectionTargetRef::fromWire(QStringLiteral("connection_001"));
        
        ok &= expect(wIdentity.isValid() &&
            wIdentity.kind() == SchematicSelectableKind::Wire &&
            wIdentity.connectionId() == QStringLiteral("connection_001") &&
            wIdentity.canonicalId() == QStringLiteral("connection_001"),
            "Wire identity slot PASS");

        const SchematicSelectionTargetRef hIdentity = SchematicSelectionTargetRef::fromHiddenWirePoint(QStringLiteral("connection_001"), QStringLiteral("endpoint_hidden_a"));
        
        ok &= expect(hIdentity.isValid() &&
            hIdentity.kind() == SchematicSelectableKind::HiddenWirePoint &&
            hIdentity.connectionId() == QStringLiteral("connection_001") &&
            hIdentity.hiddenEndpointIdentity() == QStringLiteral("endpoint_hidden_a") &&
            hIdentity.canonicalId() == QStringLiteral("connection_001::endpoint_hidden_a"),
            "HiddenWirePoint identity slot PASS");

        const SchematicSelectionTargetRef invalidHidden = SchematicSelectionTargetRef::fromHiddenWirePoint(QStringLiteral("connection_001"),
            QString());
        
        ok &= expect(!invalidHidden.isValid(), "pointer identity rejection PASS");

        const SchematicSelectionTargetRef sameRefA = SchematicSelectionTargetRef::fromComponentBlock(QStringLiteral("same_component"));
        const SchematicSelectionTargetRef sameRefB = SchematicSelectionTargetRef::fromComponentBlock(QStringLiteral("same_component"));
        
        ok &= expect(sameRefA == sameRefB, "Ref equality must not depend on pointer identity");

        return ok ? 0 : 1;
    }
}
