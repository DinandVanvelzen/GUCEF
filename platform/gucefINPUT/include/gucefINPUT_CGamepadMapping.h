/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_INPUT_CGAMEPADMAPPING_H
#define GUCEF_INPUT_CGAMEPADMAPPING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CGAMEPADMAPPINGELEMENT_H
#include "gucefINPUT_CGamepadMappingElement.h"
#define GUCEF_INPUT_CGAMEPADMAPPINGELEMENT_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPINGELEMENT_H ? */

#ifndef GUCEF_INPUT_CGAMEPADSTATE_H
#include "gucefINPUT_CGamepadState.h"
#define GUCEF_INPUT_CGAMEPADSTATE_H
#endif /* GUCEF_INPUT_CGAMEPADSTATE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The mapping of one device model to the standard gamepad layout, in the text format of the community game
 *  controller database: "GUID,name,a:b0,b:b1,leftx:a0,...,platform:Linux,". The target names a, b, x, y are
 *  positions (a = the bottom face button). Sources: "b<n>" button, "a<n>" axis with an optional "+" or "-" in front
 *  for a half axis and "~" after it for inversion, "h<n>.<mask>" a hat bit; a "+" or "-" in front of a target axis
 *  name writes one half of it.
 */
class GUCEF_INPUT_PUBLIC_CPP CGamepadMapping
{
    public:

    typedef GUCEF::vector< CGamepadMappingElement > TElementVector;

    CGamepadMapping( void );

    /**
     *  Reads one line of the text format. Unknown keys are skipped (the database has keys for other tools); a
     *  line without a valid GUID or name, or with an element whose source cannot be read, is rejected.
     */
    bool Parse( const CString& line, CString* errorText = GUCEF_NULL );

    /** The line in the text format */
    CString ToString( void ) const;

    /** 32 lowercase hexadecimal digits, or "xinput" */
    const CString& GetGuid( void ) const;
    void SetGuid( const CString& guid );

    const CString& GetName( void ) const;
    void SetName( const CString& name );

    /** The platform of the line, empty when it names none */
    const CString& GetPlatform( void ) const;
    void SetPlatform( const CString& platform );

    const TElementVector& GetElements( void ) const;
    void AddElement( const CGamepadMappingElement& element );

    /** Whether the mapping writes the given button or axis */
    bool MapsButton( EGamepadButton button ) const;
    bool MapsAxis( EGamepadAxis axis ) const;

    /**
     *  Fills the state from the raw controls of a device: buttons, axes normalised to -1..1 (a trigger at rest is -1
     *  when its range is the full axis) and hats as masks (1 up, 2 right, 4 down, 8 left). Controls that the
     *  mapping does not write are left as they are in the state.
     */
    void Apply( const bool* rawButtons, UInt32 rawButtonCount,
                const Float32* rawAxes, UInt32 rawAxisCount,
                const UInt32* rawHats, UInt32 rawHatCount,
                CGamepadState& state ) const;

    private:

    CString m_guid;
    CString m_name;
    CString m_platform;
    TElementVector m_elements;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CGAMEPADMAPPING_H ? */
