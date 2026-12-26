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

#ifndef GUCEF_GUI_CGUITARGET_H
#define GUCEF_GUI_CGUITARGET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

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
 *  Describes a UI target for a choreography step: a widget path, a scheme-prefixed
 *  locator key ("scheme:key"), or a logical screen coordinate.
 */
class GUCEF_GUI_PUBLIC_CPP CGuiTarget : public CORE::CIDataNodeSerializable
{
    public:

    enum ETargetKind
    {
        TARGETKIND_NONE = 0,
        TARGETKIND_WIDGET_PATH,
        TARGETKIND_LOCATOR_KEY,
        TARGETKIND_POINT
    };
    typedef enum ETargetKind TTargetKind;

    CGuiTarget( void );

    CGuiTarget( const CGuiTarget& src );

    virtual ~CGuiTarget();

    CGuiTarget& operator=( const CGuiTarget& src );

    bool operator==( const CGuiTarget& other ) const;

    bool operator!=( const CGuiTarget& other ) const;

    static CGuiTarget FromWidgetPath( const CString& widgetPath ,
                                      Float32 anchorX = 0.5f    ,
                                      Float32 anchorY = 0.5f    );

    static CGuiTarget FromLocatorKey( const CString& locatorKey ,
                                      Float32 anchorX = 0.5f    ,
                                      Float32 anchorY = 0.5f    );

    static CGuiTarget FromPoint( Int32 x, Int32 y );

    static CString TargetKindToString( TTargetKind kind );

    static TTargetKind StringToTargetKind( const CString& text );

    void SetKind( TTargetKind kind );

    TTargetKind GetKind( void ) const;

    void SetWidgetPath( const CString& widgetPath );

    const CString& GetWidgetPath( void ) const;

    void SetScheme( const CString& scheme );

    const CString& GetScheme( void ) const;

    void SetKey( const CString& key );

    const CString& GetKey( void ) const;

    /** Parses a "scheme:key" string into scheme and key components */
    void SetLocatorKey( const CString& locatorKey );

    /** Returns "scheme:key" when scheme is non-empty, otherwise key */
    CString GetLocatorKey( void ) const;

    void SetPoint( Int32 x, Int32 y );

    Int32 GetPointX( void ) const;

    Int32 GetPointY( void ) const;

    /** Anchor inside the resolved target rectangle, clamped to [0, 1] */
    void SetAnchor( Float32 anchorX, Float32 anchorY );

    Float32 GetAnchorX( void ) const;

    Float32 GetAnchorY( void ) const;

    void Clear( void );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    static Float32 ClampAnchor( Float32 value );

    TTargetKind m_kind;
    CString m_widgetPath;
    CString m_scheme;
    CString m_key;
    Int32 m_pointX;
    Int32 m_pointY;
    Float32 m_anchorX;
    Float32 m_anchorY;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CGUITARGET_H ? */
