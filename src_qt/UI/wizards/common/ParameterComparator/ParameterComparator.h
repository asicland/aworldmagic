//-----------------------------------------------------------------------------
// File: ParameterComparator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 17.10.2014
//
// Description:
// Comparator for finding differences in lists of model parameters.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/wizards/common/IPXactDiff.h>
#include <UI/wizards/common/ListComparator.h>

namespace AL_UI
{
    //-----------------------------------------------------------------------------
    //! Comparator for finding differences in lists of model parameters.
    //-----------------------------------------------------------------------------
    class ParameterComparator : public ListComparator<AL_IPXACTModels::Parameter>
    {
    public:
        //! The constructor.
        ParameterComparator();

        //! The destructor.
        virtual ~ParameterComparator();

        /*!
         *  Finds the differences between the two given model parameters.
         *
         *      @param [in] reference   The reference model parameter to compare to.
         *      @param [in] subject     The model parameters to compare against the reference.
         *
         *      @return Set of differences between the reference and subject.
         */
        virtual bool compare(QSharedPointer<AL_IPXACTModels::Parameter> first, QSharedPointer<AL_IPXACTModels::Parameter> second) const;

        /*!
         *  Compares the sub-elements of two model parameters.
         *
         *      @param [in] first    The first model parameters.
         *      @param [in] second   The second model parameters.
         *
         *      @return True, if the sub-elements are similar, otherwise false.
         */
        virtual bool compareFields(QSharedPointer<const AL_IPXACTModels::Parameter> first,
            QSharedPointer<const AL_IPXACTModels::Parameter> second) const;

        /*!
         *  Compares the two lists of model parameters.
         *
         *      @param [in] first    The first lists.
         *      @param [in] second   The second lists.
         *
         *      @return True, if the lists are similar, otherwise false.
         */
        bool compare(QList<QSharedPointer<AL_IPXACTModels::Parameter> > const first, QList<QSharedPointer<AL_IPXACTModels::Parameter> > const second);

        /*!
         *  Finds the differences between the sub-elements of two given model parameters.
         *
         *      @param [in] reference   The reference model parameter to compare to.
         *      @param [in] subject     The model parameter to compare against the reference.
         *
         *      @return Set of differences between the sub-elements of reference and subject.
         */
        virtual QList<QSharedPointer<IPXactDiff> > diffFields(QSharedPointer<const AL_IPXACTModels::Parameter> reference,
            QSharedPointer<const AL_IPXACTModels::Parameter> subject) const;

        /*!
         *  Returns the type for the element.
         *
         *      @return The element type.
         */
        virtual QString elementType() const;

    private:

        //! Disable copying.
        ParameterComparator(ParameterComparator const& rhs);
        ParameterComparator& operator=(ParameterComparator const& rhs);

    };

}

