//-----------------------------------------------------------------------------
// File: ComponentComparator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 16.10.2014
//
// Description:
// Comparator for finding differences in components.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

#include <UI/wizards/common/IPXactDiff.h>
#include <UI/wizards/common/IPXactElementComparator.h>

namespace AL_UI
{
    //-----------------------------------------------------------------------------
    //! Comparator for finding differences in components.
    //-----------------------------------------------------------------------------
    class ComponentComparator : public IPXactElementComparator<AL_IPXACTModels::Component>
    {
    public:

        //! The constructor.
        ComponentComparator();

        //! The destructor.
        ~ComponentComparator();

        /*!
         *  Compares the sub-elements of two components.
         *
         *      @param [in] first    The first components.
         *      @param [in] second   The second components.
         *
         *      @return True, if the sub-elements are similar, otherwise false.
         */
        bool compareFields(QSharedPointer<const AL_IPXACTModels::Component> first, QSharedPointer<const AL_IPXACTModels::Component> second) const;

        /*!
         *  Finds the differences between the two given components.
         *
         *      @param [in] reference   The component to compare to.
         *      @param [in] subject     The component to compare against the reference.
         *
         *      @return Set of differences between the reference and subject.
         */
        virtual QList<QSharedPointer<IPXactDiff> > diff(QSharedPointer<const AL_IPXACTModels::Component> reference,
            QSharedPointer<const AL_IPXACTModels::Component> subject) const;

        /*!
         *  Finds the differences between the sub-elements of two given elements.
         *
         *      @param [in] reference   The reference element to compare to.
         *      @param [in] subject     The element to compare against the reference.
         *
         *      @return Set of differences between the sub-elements of reference and subject.
         */
        QList<QSharedPointer<IPXactDiff> > diffFields(QSharedPointer<const AL_IPXACTModels::Component> reference,
            QSharedPointer<const AL_IPXACTModels::Component> subject) const;

        /*!
         *  Returns the type for the element.
         *
         *      @return The element type.
         */
        virtual QString elementType() const;

    private:

        // Disable copying.
        ComponentComparator(ComponentComparator const& rhs);
        ComponentComparator& operator=(ComponentComparator const& rhs);

        /*!
         *  Compares the VLNVs in the given components.
         *
         *      @param [in] referenceComponent  The reference component to compare to.
         *      @param [in] subjectComponent    The subject component to compare against the reference.
         *
         *      @return True, if the VLVNs are similar, otherwise false.
         */
        bool compareVLNVs(QSharedPointer<const AL_IPXACTModels::Component> referenceComponent,
            QSharedPointer<const AL_IPXACTModels::Component> subjectComponent) const;

        /*!
         *  Compares the parameters in the given components.
         *
         *      @param [in] referenceComponent  The reference component to compare to.
         *      @param [in] subjectComponent    The subject component to compare against the reference.
         *
         *      @return True, if the parameters are similar, otherwise false.
         */
        bool compareParameters(QSharedPointer<const AL_IPXACTModels::Component> referenceComponent,
            QSharedPointer<const AL_IPXACTModels::Component> subjectComponent) const;

        /*!
         *  Compares the ports in the given components.
         *
         *      @param [in] referenceComponent  The reference component to compare to.
         *      @param [in] subjectComponent    The subject component to compare against the reference.
         *
         *      @return True, if the ports are similar, otherwise false.
         */
        bool comparePorts(QSharedPointer<const AL_IPXACTModels::Component> first, QSharedPointer<const AL_IPXACTModels::Component>second) const;

        /*!
         *  Compares the views in the given components.
         *
         *      @param [in] referenceComponent  The reference component to compare to.
         *      @param [in] subjectComponent    The subject component to compare against the reference.
         *
         *      @return True, if the views are similar, otherwise false.
         */
        bool compareViews(QSharedPointer<const AL_IPXACTModels::Component> first, QSharedPointer<const AL_IPXACTModels::Component> second) const;
    };

}
