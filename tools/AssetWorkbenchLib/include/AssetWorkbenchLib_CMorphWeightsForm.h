/*
 *  AssetWorkbenchLib: the morph weights form: a slider per morph target of the model shown
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef ASSETWORKBENCHLIB_CMORPHWEIGHTSFORM_H
#define ASSETWORKBENCHLIB_CMORPHWEIGHTSFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The weights of the morph targets of the model shown, a slider each (0 to 1; the extended range check box makes it -1 to 2),
 *  and the buttons Reset (every weight to 0) and Close. The rows are made from the names it is given, in that order. It knows
 *  nothing of the model: the events say what the user did, the setters raise none. While the weights are not editable (a clip
 *  plays and sets them) the sliders and Reset are disabled and the status says why.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CMorphWeightsForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent WeightChangedEvent;       /**< TCloneableString "name=value" */
    static const CORE::CEvent ResetRequestedEvent;
    static const CORE::CEvent CloseRequestedEvent;
    static void RegisterEvents( void );

    /** The range of the sliders: normal, and with the extended range check box on */
    static const Float32 NormalMinimum;
    static const Float32 NormalMaximum;
    static const Float32 ExtendedMinimum;
    static const Float32 ExtendedMaximum;

    CMorphWeightsForm( void );
    explicit CMorphWeightsForm( GUI::CIGUIContext* context );
    virtual ~CMorphWeightsForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    /** The rows, made again when the names differ from those shown, with the values; the values are shown as they are */
    void SetWeights( const CORE::CString::StringVector& names, const GUCEF::vector< Float32 >& values );

    /** Shows the values in the rows made for the names, without events; values the rows do not have are left out */
    void ShowValues( const GUCEF::vector< Float32 >& values );

    /** Whether the user can change the weights; 'status' says what the form shows below the rows (why not, when not) */
    void SetEditable( bool editable, const CORE::CString& status );
    bool IsEditable( void ) const;

    CORE::CString GetStatus( void ) const;

    /** The slider range of the extended range check box, without an event */
    void SetExtendedRange( bool extended );
    bool IsExtendedRange( void ) const;

    UInt32 GetRowCount( void ) const;
    const CORE::CString& GetRowName( UInt32 index ) const;

    /** The value a row shows, the one of the slider */
    Float32 GetRowValue( UInt32 index ) const;

    /** The text of a row */
    CORE::CString GetRowText( UInt32 index ) const;

    /** Whether the slider of a row can be moved */
    bool IsRowEnabled( UInt32 index ) const;

    /** Changes a weight as the user does, with its event, within the range of the slider. False for an unknown name or while not editable */
    bool SetWeightValue( const CORE::CString& name, Float32 value );

    /** Presses a button as a click does: "Reset" or "Close" (tests, scripts); false for a disabled one */
    bool Press( const CORE::CString& button );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CMorphWeightsForm > TEventCallback;

    class SRow
    {
        public:

        CORE::CString name;
        GUI::CWidget* panel;
        GUI::CWidget* label;
        GUI::CWidget* slider;
        Float32 value;
        SRow( void );
    };
    typedef GUCEF::vector< SRow > TRowVector;

    void OnSliderChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRangeChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void ClearRows( void );
    Int32 GetRowHeight( void );
    void ShowRow( SRow& row, Float32 value );
    void NotifyWeight( const SRow& row );
    void ApplyRange( void );

    CMorphWeightsForm( const CMorphWeightsForm& src );
    CMorphWeightsForm& operator=( const CMorphWeightsForm& src );

    private:

    TRowVector m_rows;
    UInt32 m_generation;
    bool m_showing;     /**< the widgets are being set: their events are not choices of the user */
    bool m_editable;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CMORPHWEIGHTSFORM_H ? */
