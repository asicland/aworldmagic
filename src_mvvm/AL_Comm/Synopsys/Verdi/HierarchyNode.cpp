#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Synopsys/Verdi/HierarchyNode.h>

namespace AL_Comm
{
    namespace Synopsys
    {
        namespace Verdi
        {
            HierarchyNode::HierarchyNode()
                : _Type(ParseType::Unknown)
            {
            }

            HierarchyNode::HierarchyNode(const QString& name) :
                _ModuleName(name)
                , _UnitName(name)
                , _Type(ParseType::Unknown)
            {
            }

            HierarchyNode::~HierarchyNode()
            {
            }

            QString HierarchyNode::ModuleName() const
            {
                return _ModuleName;
            }

            void HierarchyNode::SetModuleName(const QString& moduleName)
            {
                _ModuleName = moduleName;
            }

            QString HierarchyNode::UnitName() const
            {
                return _UnitName;
            }

            void HierarchyNode::SetUnitName(const QString& unitName)
            {
                _UnitName = unitName;
            }

            HierarchyNode::ParseType HierarchyNode::Type() const
            {
                return _Type;
            }

            QString HierarchyNode::TypeString() const
            {
                switch (_Type)
                {
                case ParseType::A: return QStringLiteral("[A: Architecture]");
                case ParseType::M: return QStringLiteral("[M: Module]");
                case ParseType::F: return QStringLiteral("[F: Function]");
                case ParseType::FU: return QStringLiteral("[FU: Unused Function]");
                case ParseType::C: return QStringLiteral("[C: Procedure]");
                case ParseType::CU: return QStringLiteral("[CU: Unused Procedure]");
                case ParseType::T: return QStringLiteral("[T: Task]");
                case ParseType::TU: return QStringLiteral("[TU: Unused Task]");
                case ParseType::FI: return QStringLiteral("[FI: Function Input/Output Argument]");
                case ParseType::FIU: return QStringLiteral("[FIU: Unused Function Input/Output Argument]");
                case ParseType::TI: return QStringLiteral("[TI: Task Input/Output Argument]");
                case ParseType::TIU: return QStringLiteral("[TIU: Unused Task Input/Output Argument]");
                case ParseType::ATI: return QStringLiteral("[ATI: Automatic Task Input/Output Argument]");
                case ParseType::ATIU: return QStringLiteral("[ATIU: Unused Automatic Task Input/Output Argument]");
                case ParseType::AT: return QStringLiteral("[AT: Automatic Task]");
                case ParseType::ATU: return QStringLiteral("[ATU: Unused Automatic Task]");
                case ParseType::N: return QStringLiteral("[N: Name]");
                case ParseType::P: return QStringLiteral("[P: Program]");
                case ParseType::G: return QStringLiteral("[G: Generate Block]");
                case ParseType::B: return QStringLiteral("[B: Block]");
                case ParseType::U: return QStringLiteral("[U: User Defined Item/Macro]");
                case ParseType::I: return QStringLiteral("[I: Interface]");
                case ParseType::D: return QStringLiteral("[D: Define Name]");
                case ParseType::SUBPROG_SET: return QStringLiteral("[SUBPROG_SET: Subprogram Set]");
                case ParseType::BLOCK_SET: return QStringLiteral("[BLOCK_SET: Block Set]");
                case ParseType::PB: return QStringLiteral("[PB: Program Block]");
                case ParseType::CLASS: return QStringLiteral("[CLASS: Class]");
                case ParseType::PSL_ASSERT: return QStringLiteral("[PSL_ASSERT: PSL Assert]");
                case ParseType::PSL_COVER: return QStringLiteral("[PSL_COVER: PSL Cover]");
                case ParseType::PSL_ASSUME: return QStringLiteral("[PSL_ASSUME: PSL Assume]");
                case ParseType::SVA_BIND: return QStringLiteral("[SVA_BIND: SVA Bind]");
                case ParseType::SVA_ASSERT_SET: return QStringLiteral("[SVA_ASSERT_SET: SVA Assert Set]");
                case ParseType::SVA_ASSERT_PRO: return QStringLiteral("[SVA_ASSERT_PRO: SVA Assert Property]");
                case ParseType::SVA_PROP: return QStringLiteral("[SVA_PROP: SVA Property]");
                case ParseType::SVA_SEQ: return QStringLiteral("[SVA_SEQ: SVA Sequence]");
                case ParseType::SVA_COVER: return QStringLiteral("[SVA_COVER: SVA Cover]");
                case ParseType::SVA_ASSUME: return QStringLiteral("[SVA_ASSUME: SVA Assume]");
                case ParseType::ITF: return QStringLiteral("[ITF: Interface Port]");
                case ParseType::MOD_PORT: return QStringLiteral("[MOD_PORT: Module Port]");
                case ParseType::Unknown:
                default:
                    return QStringLiteral("[Unknown: Unknown]");
                }
            }

            void HierarchyNode::SetType(HierarchyNode::ParseType type)
            {
                _Type = type;
            }

            int HierarchyNode::ChildCount() const
            {
                return _Children.count();
            }

            QSharedPointer<HierarchyNode> HierarchyNode::ChildAt(int index) const
            {
                if (index < 0 || index >= _Children.count())
                {
                    return QSharedPointer<HierarchyNode>();
                }

                return _Children.at(index);
            }

            void HierarchyNode::AddChild(const QSharedPointer<HierarchyNode>& child)
            {
                if (!child)
                {
                    return;
                }

                _Children.append(child);
            }

            bool HierarchyNode::RemoveChildAt(int index)
            {
                if (index < 0 || index >= _Children.count())
                {
                    return false;
                }

                _Children.removeAt(index);
                return true;
            }

            void HierarchyNode::ClearChildren()
            {
                _Children.clear();
            }

        }; // end of 'namespace Verdi'
    }; // end of 'namespace Synopsys'
}; // end of 'namespace AL_Comm'

