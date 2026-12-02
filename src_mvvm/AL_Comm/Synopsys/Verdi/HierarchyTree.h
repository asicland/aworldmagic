#pragma once

#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Synopsys/Verdi/HierarchyNode.h>

namespace AL_Comm
{
    namespace Synopsys
    {
        namespace Verdi
        {
            class AL_COMM_EXPORT HierarchyTree
            {
            public:
                explicit HierarchyTree();
                virtual ~HierarchyTree();

            public:
                QSharedPointer<HierarchyNode> Root() const;
                void SetRoot(const QSharedPointer<HierarchyNode>& root);
                bool HasRoot() const;
                void ClearRoot();
                QList<QSharedPointer<HierarchyNode>> NodesAtDepth(int depth) const;
                void PrintNodesAtDepth(int depth) const;

            private:
                QSharedPointer<HierarchyNode> _Root;
            };

        }; // end of 'namespace Verdi'
    }; // end of 'namespace Synopsys'
}; // end of 'namespace AL_Comm'

