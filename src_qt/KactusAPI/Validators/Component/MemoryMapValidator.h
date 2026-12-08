//-----------------------------------------------------------------------------
// File: MemoryMapValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 25.11.2015
//
// Description:
// Validator for the ipxact:memoryMap.
//-----------------------------------------------------------------------------

#pragma once










namespace AL_KactusAPI
{
namespace Validator
{
    class AddressBlockValidator;
    class SubspaceMapValidator;

    //-----------------------------------------------------------------------------
    //! Validator for the ipxact:memoryMap.
    //-----------------------------------------------------------------------------
    //class IPXACTMODELS_EXPORT MemoryMapValidator: public MemoryMapBaseValidator
    class AL_KactusAPI_EXPORT MemoryMapValidator: public MemoryMapBaseValidator
{
public:

	/*!
	 *  The constructor.
	 *
	 *      @param [in] expressionParser        The parser to use for solving expressions.
     *      @param [in] addressBlockValidator   Validator used for address blocks.
     *      @param [in] subspaceValidator       Validator used for subspace maps.
     *      @param [in] component               The containing component.
	 */
    MemoryMapValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        QSharedPointer<AddressBlockValidator> addressBlockValidator,
        QSharedPointer<SubspaceMapValidator> subspaceValidator,
        QSharedPointer<AL_IPXACTModels::Component> component);

	//! The destructor.
	virtual ~MemoryMapValidator() override final = default;
    
    /*!
     *  Change the containing component.
     *
     *      @param [in] newComponent    The selected component.
     */
    void componentChange(QSharedPointer<AL_IPXACTModels::Component> newComponent);

    /*!
     *  Validates the given memory map.
     *
     *      @param [in] memoryMap   The memory map to validate.
     *
     *      @return True, if the memory map is valid IP-XACT, otherwise false.
     */
    virtual bool validate(QSharedPointer<AL_IPXACTModels::MemoryMap> memoryMap) const;

    /*!
     *  Check if the memory map contains valid address unit bits.
     *
     *      @param [in] memoryMap   The selected memory map.
     *
     *      @return True, if the address unit bits is valid, otherwise false.
     */
    bool hasValidAddressUnitBits(QSharedPointer<AL_IPXACTModels::MemoryMap> memoryMap) const;

    /*!
     *  Check if the memory map contains valid memory remaps.
     *
     *      @param [in] memoryMap   The selected memory map.
     *
     *      @return True, if the memory remaps are valid, otherwise false.
     */
    bool hasValidMemoryRemaps(QSharedPointer<AL_IPXACTModels::MemoryMap> memoryMap) const;

    /*!
     *  Check if the memory remap remap state is valid.
     *
     *      @param [in] memoryRemap     The selected memory remap.
     *
     *      @return True, if the remap state is valid, otherwise false.
     */
    bool remapStateIsNotValid(QSharedPointer<AL_IPXACTModels::MemoryRemap> memoryRemap) const;

    /*!
     *  Locate errors within a memory map.
     *
     *      @param [in] errors      List of found errors.
     *      @param [in] memoryMap   The selected memory map.
     *      @param [in] context     Context to help locate the error.
     */
    virtual void findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::MemoryMap> memoryMap,
        QString const& context) const;

private:

	// Disable copying.
	MemoryMapValidator(MemoryMapValidator const& rhs);
	MemoryMapValidator& operator=(MemoryMapValidator const& rhs);

    /*!
     *  Locate errors within memory map address unit bits.
     *
     *      @param [in] errors      List of found errors.
     *      @param [in] memoryMap   The selected memory map.
     *      @param [in] context     Context to help locate the error.
     */
    void findErrorsInAddressUnitBits(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::MemoryMap> memoryMap,
        QString const& context) const;

    /*!
     *  Locate errors within memory map memory remaps.
     *
     *      @param [in] errors      List of found errors.
     *      @param [in] memoryMap   The selected memory map.
     *      @param [in] context     Context to help locate the error.
     */
    void findErrorsInMemoryRemaps(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::MemoryMap> memoryMap,
        QString const& context) const;

    //-----------------------------------------------------------------------------
    // Data.
    //-----------------------------------------------------------------------------

    //! The available remap states.
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::RemapState> > > availableRemapStates_;
};


} // namespace Validator
} // namespace AL_KactusAPI

