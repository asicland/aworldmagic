#pragma once

#include <AL_ViewModel/BuildOptionsH.h>
#include <AL_Interface/Model.h>
#include <AL_Interface/ViewModel.h>

namespace AL_ViewModel
{
    class Base : public AL_Interface::ViewModel
    {
        Q_OBJECT

    private:
        QSharedPointer<AL_Interface::ModelMain> _ModelMain;

    protected:
        explicit Base(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent);
      
    protected:
        QSharedPointer<AL_Interface::ModelMain> GetModelMain();
        VLNV ConvertToVlnv(QVariant modelData, QSharedPointer<QSortFilterProxyModel> filter);
        /*!
         * Read the leaf VLNV stored on the library item.
         * Added: 19.10.2026
         *
         * Uses LibraryItem::getVLNV() so Bus and Component types stay as stored.
         * When filter is set, modelData is mapped to the source index first.
         * A null filter uses the index pointer as-is (Global Library tree).
         *
         * @param [in] modelData QModelIndex of the leaf.
         * @param [in] filter    Proxy in front of the library model, or null.
         * @return The item VLNV, or an invalid VLNV when the index is unusable.
         */
        VLNV VlnvFromLibraryItem(QVariant modelData, QSortFilterProxyModel* filter);
        QString ConvertToDir(QVariant modelData);
        QString ConvertToDir(QVariant modelData, QSharedPointer<QSortFilterProxyModel> filter);
        QString ConvertToFileDir(QVariant modelData);
        QString ConvertToFileDir(QVariant modelData, QSharedPointer<QSortFilterProxyModel> filter);
    };
};

