//-----------------------------------------------------------------------------
// File: MemoryMapBaseValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 25.11.2015
//
// Description:
// Validator for the memoryMap base class.
//-----------------------------------------------------------------------------

#pragma once








namespace AL_KactusAPI
{
namespace Validator
{
    class AddressBlockValidator;
    class SubspaceMapValidator;

    //-----------------------------------------------------------------------------
    //! Validator for the base ipxact:memoryMap.
    //-----------------------------------------------------------------------------
    //class IPXACTMODELS_EXPORT MemoryMapBaseValidator
    class AL_KactusAPI_EXPORT MemoryMapBaseValidator
{
public:

	/*!
	 *  The constructor.
	 *
	 *      @param [in] expressionParser        The parser to use for solving expressions.
     *      @param [in] addressBlockValidator   Validator used for address blocks.
	 */
    MemoryMapBaseValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        QSharedPointer<AddressBlockValidator> addressBlockValidator,
        QSharedPointer<SubspaceMapValidator> subspaceValidator);

	/*!
     *  The destructor.
     */
	virtual ~MemoryMapBaseValidator() = default;
    
    /*!
     *  Change the containing component.
     *
     *      @param [in] newComponent    The selected component.
     */
    void componentChange(QSharedPointer<AL_IPXACTModels::Component> newComponent);

    /*!
     *  Get the validator used for address blocks.
     *
     *      @return The validator used for address blocks.
     */
    QSharedPointer<AddressBlockValidator> getAddressBlockValidator() const;

    /*!
     *  Get the validator used for subspace maps.
     *
     *      @return The validator used for subspace maps.
     */
    QSharedPointer<SubspaceMapValidator> getSubspaceValidator() const;

    /*!
     *  Validates the given memory map base.
     *
     *      @param [in] memoryMapBase       The memory map base to validate.
     *      @param [in] addressUnitBits     The address unit bits used by the memory map.
     *
     *      @return True, if the memory map base is valid IP-XACT, otherwise false.
     */
    virtual bool validate(QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase, QString const& addressUnitBits) const;

    /*!
     *  Check if the memory map base contains a valid name.
     *
     *      @param [in] memoryMapBase   The selected memory map base.
     *
     *      @return True, if the name is valid, otherwise false.
     */
    bool hasValidName(QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase) const;

    /*!
     *  Check if the memory map base contains a valid isPresent value.
     *
     *      @param [in] memoryMapBase   The selected memory map base.
     *
     *      @return True, if the isPresent is valid, otherwise false.
     */
    bool hasValidIsPresent(QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase) const;

    /*!
     *  Check if the memory map base contains valid memory blocks.
     *
     *      @param [in] memoryMapBase       The selected memory map base.
     *      @param [in] addressUnitBits     The address unit bits used by the memory map.
     *
     *      @return True, if the memory blocks are valid, otherwise false.
     */
    bool hasValidMemoryBlocks(QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase, QString const& addressUnitBits) const;

    /*!
     *  Locate errors within a memory map base.
     *
     *      @param [in] errors              List of found errors.
     *      @param [in] memoryMapBase       The selected memory map base.
     *      @param [in] addressUnitBits     The address unit bits used by the memory map.
     *      @param [in] context             Context to help locate the error.
     */
    virtual void findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase,
        QString const& addressUnitBits, QString const& context) const;

protected:

    /*!
     *  Get the expression parser.
     *
     *      @return The used expression parser.
     */
    QSharedPointer<AL_KactusAPI::ExpressionParser> getExpressionParser() const;

private:

	// Disable copying.
	MemoryMapBaseValidator(MemoryMapBaseValidator const& rhs);
	MemoryMapBaseValidator& operator=(MemoryMapBaseValidator const& rhs);

    /*!
     *  Check if the memory block overlaps with another memory block.
     *
     *      @param [in] memoryBlock         The selected memory block.
     *      @param [in] memoryMapBase       The selected memory map base.
     *      @param [in] memoryBlockIndex    The index of the memory block.
     *
     *      @return True, if the memory blocks overlap, otherwise false.
     */
    bool memoryBlockOverlaps(QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock,
        QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase, int memoryBlockIndex) const;

    /*!
     *  Check if two memory blocks overlap.
     *
     *      @param [in] memoryBlock     The selected memory block.
     *      @param [in] comparedBlock   The compared memory block.
     */
    bool twoMemoryBlocksOverlap(QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock,
        QSharedPointer<AL_IPXACTModels::MemoryBlockBase> comparedBlock) const;

    /*!
     *  Get the range of the selected memory block
     *
     *      @param [in] block   The selected memory block.
     *
     *      @return Range of the selected memory block.
     */
    quint64 getBlockRange(QSharedPointer<AL_IPXACTModels::MemoryBlockBase> block) const;

    /*!
     *  Get the address space referenced by the selected subspace map.
     *
     *      @param [in] subspace    The selected subspace map.
     *
     *      @return The referenced address space.
     */
    QSharedPointer<AL_IPXACTModels::AddressSpace> getReferencedAddressSpace(QSharedPointer<AL_IPXACTModels::SubSpaceMap> subspace) const;

    /*!
     *  Get the segment referenced by the selected subspace map.
     *
     *      @param [in] subspace            The selected subspace map.
     *      @param [in] containingSpace     Address space referenced by the subspace map.
     *
     *      @return Segment referened by the selected subspace map.
     */
    QSharedPointer<AL_IPXACTModels::Segment> getReferencedSegment(QSharedPointer<AL_IPXACTModels::SubSpaceMap> subspace,
        QSharedPointer<AL_IPXACTModels::AddressSpace> containingSpace) const;

    /*!
     *  Check if the address block width is a multiplication of address unit bits.
     *
     *      @param [in] addressUnitBits     The address unit bits.
     *      @param [in] addressBlock        The selected address block.
     *
     *      @return True, if the address block width is a multiplication of address unit bits, otherwise false.
     */
    bool addressBlockWidthIsMultiplicationOfAUB(QString const& addressUnitBits,
        QSharedPointer<AL_IPXACTModels::AddressBlock> addressBlock) const;
    
    /*!
     *  Find errors within a name.
     *
     *      @param [in] errors          List of found errors.
     *      @param [in] memoryMapBase   The selected memory map base.
     *      @param [in] context         Context to help locate the error.
     */
    void findErrorsInName(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase,
        QString const& context) const;

    /*!
     *  Find errors within a isPresent.
     *
     *      @param [in] errors          List of found errors.
     *      @param [in] memoryMapBase   The selected memory map base.
     *      @param [in] context         Context to help locate the error.
     */
    void findErrorsInIsPresent(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase,
        QString const& context) const;

    /*!
     *  Find errors within address blocks.
     *
     *      @param [in] errors              List of found errors.
     *      @param [in] memoryMapBase       The selected memory map base.
     *      @param [in] addressUnitBits     The address unit bits used by the memory map.
     *      @param [in] context             Context to help locate the error.
     */
    void findErrorsInAddressBlocks(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase,
        QString const& addressUnitBits, QString const& context) const;

    /*!
     *  Find errors within overlapping memory blocks.
     *
     *      @param [in] errors          List of found errors.
     *      @param [in] memoryMapBase   The selected memory map base.
     *      @param [in] memoryBlock     The selected memory block.
     *      @param [in] blockIndex      The index of the address block.
     *      @param [in] context         Context to help locate the error.
     */
    void findErrorsInOverlappingBlocks(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMapBase,
        QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock, int blockIndex, QString const& context) const;

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! The expression parser to use.
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

    //! The used address block validator.
    QSharedPointer<AddressBlockValidator> addressBlockValidator_;

    //! Validator for subspace maps.
    QSharedPointer<SubspaceMapValidator> subspaceValidator_;

    //! Interface for accessomg bus interfaces.
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > > availableBusInterfaces_;

    //! List of available address spaces.
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AddressSpace> > > availableSpaces_;
};


} // namespace Validator
} // namespace AL_KactusAPI

