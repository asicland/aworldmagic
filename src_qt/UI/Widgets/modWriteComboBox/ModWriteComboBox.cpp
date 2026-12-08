#include <UI/BuildOptions.h>
/* 
 *  	Created on: 27.8.2012
 *      Author: Antti Kamppi
 * 		filename: ModWriteComboBox.cpp
 *		Project: Kactus 2
 */

#include "ModWriteComboBox.h"

namespace AL_UI
{

    ModWriteComboBox::ModWriteComboBox(QWidget *parent):
    QComboBox(parent) {

        setEditable(false);

        for (unsigned int i = 0; i <= General::MODIFIED_WRITE_COUNT; ++i) {
            addItem(General::MODIFIED_WRITE_STRINGS[i]);
        }
    }

    ModWriteComboBox::~ModWriteComboBox() {
    }

    General::ModifiedWrite ModWriteComboBox::getCurrentValue() const {
        return static_cast<General::ModifiedWrite>(currentIndex());
    }

    void ModWriteComboBox::setCurrentValue( General::ModifiedWrite modWriteValue ) {
        setCurrentIndex(modWriteValue);
    }

}; // end of 'namespace AL_UI'
