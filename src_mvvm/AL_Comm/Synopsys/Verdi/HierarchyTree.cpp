#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Synopsys/Verdi/HierarchyTree.h>

namespace
{
    void CollectNodesAtDepth(const QSharedPointer<AL_Comm::Synopsys::Verdi::HierarchyNode>& node,
        int currentDepth,
        int targetDepth,
        QList<QSharedPointer<AL_Comm::Synopsys::Verdi::HierarchyNode>>& outList)
    {
        if (!node)
        {
            return;
        }

        if (currentDepth == targetDepth)
        {
            outList.append(node);
            return;
        }

        if (currentDepth > targetDepth)
        {
            return;
        }

        for (int i = 0; i < node->ChildCount(); ++i)
        {
            CollectNodesAtDepth(node->ChildAt(i), currentDepth + 1, targetDepth, outList);
        }
    }
}

namespace AL_Comm
{
    namespace Synopsys
    {
        namespace Verdi
        {
            HierarchyTree::HierarchyTree()
            {
            }

            HierarchyTree::~HierarchyTree()
            {
            }

            QSharedPointer<HierarchyNode> HierarchyTree::Root() const
            {
                return _Root;
            }

            void HierarchyTree::SetRoot(const QSharedPointer<HierarchyNode>& root)
            {
                _Root = root;
            }

            bool HierarchyTree::HasRoot() const
            {
                return !_Root.isNull();
            }

            void HierarchyTree::ClearRoot()
            {
                _Root.clear();
            }

            QList<QSharedPointer<HierarchyNode>> HierarchyTree::NodesAtDepth(int depth) const
            {
                QList<QSharedPointer<HierarchyNode>> result;
                if (depth < 0 || !_Root)
                {
                    return result;
                }

                CollectNodesAtDepth(_Root, 0, depth, result);
                return result;
            }

            void HierarchyTree::PrintNodesAtDepth(int depth) const
            {
                const QList<QSharedPointer<HierarchyNode>> nodes = NodesAtDepth(depth);
                if (nodes.isEmpty())
                {
                    ALOGD(QStringLiteral("HierarchyTree::PrintNodesAtDepth depth=%1, no nodes").arg(depth));
                    return;
                }

                ALOGD(QStringLiteral("HierarchyTree::PrintNodesAtDepth depth=%1, count=%2")
                    .arg(depth)
                    .arg(nodes.count()));

                for (const QSharedPointer<HierarchyNode>& node : nodes)
                {
                    if (node)
                    {
                        ALOGD( QStringLiteral("M=%1 U=%2 Type=%3")
                            .arg(node->ModuleName())
                            .arg(node->UnitName())
                            .arg(node->TypeString())
                         );
                    }
                }
            }

        }; // end of 'namespace Verdi'
    }; // end of 'namespace Synopsys'
}; // end of 'namespace AL_Comm'

