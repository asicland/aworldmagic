//-----------------------------------------------------------------------------
// FileSet: FileSetValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Janne Virtanen
// Date: 20.11.2015
//
// Description:
// Validator for ipxact:FileSet.
//-----------------------------------------------------------------------------

#pragma once










namespace AL_KactusAPI
{
namespace Validator
{
    class FileValidator;

    //-----------------------------------------------------------------------------
    //! Validator for ipxact:FileSet.
    //-----------------------------------------------------------------------------
    //class IPXACTMODELS_EXPORT FileSetValidator
    class AL_KactusAPI_EXPORT FileSetValidator
{
public:

	/*!
	 *  The constructor.
	 *
	 */
    FileSetValidator(QSharedPointer<FileValidator> fileValidator,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser);

	//! The destructor.
	~FileSetValidator() = default;

    // Disable copying.
    FileSetValidator(FileSetValidator const& rhs) = delete;
    FileSetValidator& operator=(FileSetValidator const& rhs) = delete;

    /*!
     *  Validates the given FileSet.
     *
     *      @param [in] FileSet           The FileSet to validate.
     *
     *      @return True, if the FileSet is valid IP-XACT, otherwise false.
     */
    bool validate(QSharedPointer<AL_IPXACTModels::FileSet> FileSet) const;
    
    /*!
     *  Check if the name is valid.
     *
     *      @param [in] name    The name to be evaluated.
     *
     *      @return True, if the name is valid, otherwise false.
     */
    bool hasValidName(QString const& name) const;

    /*!
     *  Check if a file builder has a valid replace default flags value.
     *
     *      @param [in] builder     The selected file builder.
     *
     *      @return True, if the replace default flags valie is valid, false otherwise.
     */
    bool fileBuilderHasValidReplaceDefaultFlags(QSharedPointer<AL_IPXACTModels::FileBuilder> builder) const;

    /*!
     *  Finds possible errors in a FileSet and creates a list of them.
     *
     *      @param [in] errors      List of found errors.
     *      @param [in] FileSet   The FileSet whose errors to find.
     *      @param [in] context     Context to help locate the errors.
     */
    void findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::FileSet> FileSet,
		QString const& context) const;

private:

    //! The used file validator.
    QSharedPointer<FileValidator> fileValidator_;

    //! The used expression parser.
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;
};


} // namespace Validator
} // namespace AL_KactusAPI

