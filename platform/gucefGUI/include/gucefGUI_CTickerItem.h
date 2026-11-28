/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CTICKERITEM_H
#define GUCEF_GUI_CTICKERITEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One item of a ticker (CTicker): a styled text run with an optional icon, a colour and a link. The item a CITickerModel
 *  gives is a copy; the ticker keeps what it needs of it.
 */
class GUCEF_GUI_PUBLIC_CPP CTickerItem
{
    public:

    CTickerItem( void );

    explicit CTickerItem( const CString& text );

    CTickerItem( const CTickerItem& src );

    ~CTickerItem();

    CTickerItem& operator=( const CTickerItem& src );

    bool operator==( const CTickerItem& other ) const;

    bool operator!=( const CTickerItem& other ) const;

    void SetText( const CString& text );

    const CString& GetText( void ) const;

    /** Whether the text is bold (in the bold font of the ticker) */
    void SetBold( bool bold );

    bool IsBold( void ) const;

    /** The name of the picture drawn before the text, as an image alias of the context or a VFS path; empty for none */
    void SetIcon( const CString& iconAlias );

    const CString& GetIcon( void ) const;

    /** The colour of the text (the up and down of a price); the colour of the ticker when there is none */
    void SetColour( const CColour& colour );

    void ClearColour( void );

    bool HasColour( void ) const;

    const CColour& GetColour( void ) const;

    /** What a click on the item opens: a target the application knows (a topic id, an address); empty for none */
    void SetLink( const CString& link );

    const CString& GetLink( void ) const;

    bool HasLink( void ) const;

    private:

    CString m_text;
    bool m_bold;
    CString m_icon;
    CColour m_colour;
    bool m_hasColour;
    CString m_link;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CTICKERITEM_H ? */
