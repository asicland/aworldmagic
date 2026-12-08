#include <UI/BuildOptions.h>
/* 
 *  	Created on: 27.8.2012
 *      Author: Antti Kamppi
 * 		filename: TestConstraintComboBox.cpp
 *		Project: Kactus 2
 */

#include "TestConstraintComboBox.h"

namespace AL_UI
{

    TestConstraintComboBox::TestConstraintComboBox(QWidget *parent):
    QComboBox(parent) {
        setEditable(false);

        for (unsigned int i = 0; i <= General::TESTCONSTRAINT_COUNT; ++i) {
            addItem(General::TEST_CONSTRAINT_STRINGS[i]);
        }
    }

    TestConstraintComboBox::~TestConstraintComboBox() {
    }

    General::TestConstraint TestConstraintComboBox::getCurrentValue() const {
        return static_cast<General::TestConstraint>(currentIndex());
    }

    void TestConstraintComboBox::setCurrentValue( General::TestConstraint testConstraint ) {
        setCurrentIndex(testConstraint);
    }

}; // end of 'namespace AL_UI'
