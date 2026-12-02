#pragma once

#include <AL_Comm/BuildOptions.h>

namespace AL_Comm
{
    namespace Synopsys
    {
        namespace Verdi
        {
            class AL_COMM_EXPORT HierarchyNode
            {
            public:
                enum class ParseType
                {
                    A, // Architecture
                    M, // Module
                    F, // Function
                    FU, // Unused Function
                    C, // Procedure
                    CU, // Unused Procedure
                    T, // Task
                    TU, // Unused Task
                    FI, // Function Input/Output Argument
                    FIU, // Unused Function Input/Output Argument
                    TI, // Task Input/Output Argument
                    TIU, // Unused Task Input/Output Argument
                    ATI, // Automatic Task Input/Output Argument
                    ATIU, // Unused Automatic Task Input/Output Argument
                    AT, // Automatic Task
                    ATU, // Unused Automatic Task
                    N, // Name
                    P, // Program
                    G, // Generate Block
                    B, // Block
                    U, // User Defined Item/Macro
                    I, // Interface
                    D, // Define Name
                    SUBPROG_SET, // Subprogram Set
                    BLOCK_SET, // Block Set
                    PB, // Program Block
                    CLASS, // Class
                    PSL_ASSERT, // PSL Assert
                    PSL_COVER, // PSL Cover
                    PSL_ASSUME, // PSL Assume
                    SVA_BIND, // SVA Bind
                    SVA_ASSERT_SET, // SVA Assert Set
                    SVA_ASSERT_PRO, // SVA Assert Property
                    SVA_PROP, // SVA Property
                    SVA_SEQ, // SVA Sequence
                    SVA_COVER, // SVA Cover
                    SVA_ASSUME, // SVA Assume
                    ITF, // Interface Port
                    MOD_PORT, // Module Port
                    Unknown // Unknown
                };

                explicit HierarchyNode();
                explicit HierarchyNode(const QString& name);
                virtual ~HierarchyNode();

            public:
                QString ModuleName() const;
                void SetModuleName(const QString& moduleName);
                QString UnitName() const;
                void SetUnitName(const QString& unitName);
                ParseType Type() const;
                QString TypeString() const;
                void SetType(ParseType type);

                int ChildCount() const;
                QSharedPointer<HierarchyNode> ChildAt(int index) const;
                void AddChild(const QSharedPointer<HierarchyNode>& child);
                bool RemoveChildAt(int index);
                void ClearChildren();

            private:
                QString _ModuleName;
                QString _UnitName;
                ParseType _Type;
                QVector<QSharedPointer<HierarchyNode>> _Children;
            };

        }; // end of 'namespace Verdi'
    }; // end of 'namespace Synopsys'
}; // end of 'namespace AL_Comm'

