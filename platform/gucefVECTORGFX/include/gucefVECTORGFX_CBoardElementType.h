/*
 *  gucefVECTORGFX: a type of the elements of a board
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

#ifndef GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H
#define GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDPORT_H
#include "gucefVECTORGFX_CBoardPort.h"
#define GUCEF_VECTORGFX_CBOARDPORT_H
#endif /* GUCEF_VECTORGFX_CBOARDPORT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTYSCHEMA_H
#include "gucefVECTORGFX_CScenePropertySchema.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTYSCHEMA_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTYSCHEMA_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDZONE_H
#include "gucefVECTORGFX_CBoardZone.h"
#define GUCEF_VECTORGFX_CBOARDZONE_H
#endif /* GUCEF_VECTORGFX_CBOARDZONE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDSIZERULE_H
#include "gucefVECTORGFX_CBoardSizeRule.h"
#define GUCEF_VECTORGFX_CBOARDSIZERULE_H
#endif /* GUCEF_VECTORGFX_CBOARDSIZERULE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CSceneElement;

/*-------------------------------------------------------------------------*/

/** A type of the elements of a board: a shape, a node with ports and zones, an attachment, a frame or a connector. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardElementType
{
    public:

    static const CORE::CString ShapeRectangle;
    static const CORE::CString ShapeRounded;
    static const CORE::CString ShapeEllipse;
    static const CORE::CString ShapeDiamond;
    static const CORE::CString Note;   /**< a sticky note */
    static const CORE::CString Text;
    static const CORE::CString Frame;   /**< carries its children */
    static const CORE::CString Group;
    static const CORE::CString Connector;
    static const CORE::CString LayerElement;   /**< a named layer (CSceneLayer) */

    CBoardElementType( void );

    const CORE::CString& GetId( void ) const { return m_id; }
    void SetId( const CORE::CString& value ) { m_id = value; }

    UInt32 GetVersion( void ) const { return m_version; }
    void SetVersion( UInt32 value ) { m_version = value; }

    const CORE::CString& GetName( void ) const { return m_name; }
    void SetName( const CORE::CString& value ) { m_name = value; }

    const CORE::CString& GetCategory( void ) const { return m_category; }
    void SetCategory( const CORE::CString& value ) { m_category = value; }

    const CORE::CString::StringVector& GetKeywords( void ) const { return m_keywords; }
    CORE::CString::StringVector& GetKeywords( void ) { return m_keywords; }
    void SetKeywords( const CORE::CString::StringVector& value ) { m_keywords = value; }

    /** One or two letters or a symbol of the font, drawn before the title */
    const CORE::CString& GetIcon( void ) const { return m_icon; }
    void SetIcon( const CORE::CString& value ) { m_icon = value; }

    const CORE::CString& GetColour( void ) const { return m_colour; }
    void SetColour( const CORE::CString& value ) { m_colour = value; }

    /** The name of a drawing, empty for the built in one */
    const CORE::CString& GetDrawing( void ) const { return m_drawing; }
    void SetDrawing( const CORE::CString& value ) { m_drawing = value; }

    const CORE::CString& GetTitleProperty( void ) const { return m_titleProperty; }
    void SetTitleProperty( const CORE::CString& value ) { m_titleProperty = value; }

    /** Shown as lines below the title */
    const CORE::CString::StringVector& GetTextProperties( void ) const { return m_textProperties; }
    CORE::CString::StringVector& GetTextProperties( void ) { return m_textProperties; }

    const CScenePropertySchema& GetProperties( void ) const { return m_properties; }
    CScenePropertySchema& GetProperties( void ) { return m_properties; }
    void SetProperties( const CScenePropertySchema& value ) { m_properties = value; }

    const TBoardPortVector& GetPorts( void ) const { return m_ports; }
    TBoardPortVector& GetPorts( void ) { return m_ports; }

    const TBoardZoneVector& GetZones( void ) const { return m_zones; }
    TBoardZoneVector& GetZones( void ) { return m_zones; }

    const CBoardSizeRule& GetSizeRule( void ) const { return m_sizeRule; }
    CBoardSizeRule& GetSizeRule( void ) { return m_sizeRule; }
    void SetSizeRule( const CBoardSizeRule& value ) { m_sizeRule = value; }

    bool IsNode( void ) const { return m_isNode; }
    void SetIsNode( bool value ) { m_isNode = value; }

    bool IsAttachment( void ) const { return m_isAttachment; }
    void SetIsAttachment( bool value ) { m_isAttachment = value; }

    /** Moves its children */
    bool IsContainer( void ) const { return m_isContainer; }
    void SetIsContainer( bool value ) { m_isContainer = value; }

    bool IsHiddenFromPalette( void ) const { return m_hiddenFromPalette; }
    void SetIsHiddenFromPalette( bool value ) { m_hiddenFromPalette = value; }

    const CBoardZone* FindZone( const CORE::CString& zoneId ) const;

    /** The value of the property of the element, or else the default of the type */
    CSceneValue GetValue( const CSceneElement& element, const CORE::CString& property ) const;

    /** The ports of an element: those that always exist and those its properties ask for (true, a number but 0, a text) */
    void GetPorts( const CSceneElement& element, TBoardPortVector& elementPorts ) const;

    private:

    CORE::CString m_id;
    UInt32 m_version;
    CORE::CString m_name;
    CORE::CString m_category;
    CORE::CString::StringVector m_keywords;
    CORE::CString m_icon;
    CORE::CString m_colour;
    CORE::CString m_drawing;
    CORE::CString m_titleProperty;
    CORE::CString::StringVector m_textProperties;
    CScenePropertySchema m_properties;
    TBoardPortVector m_ports;
    TBoardZoneVector m_zones;
    CBoardSizeRule m_sizeRule;
    bool m_isNode;
    bool m_isAttachment;
    bool m_isContainer;
    bool m_hiddenFromPalette;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CBoardElementType > TBoardElementTypeVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H ? */
