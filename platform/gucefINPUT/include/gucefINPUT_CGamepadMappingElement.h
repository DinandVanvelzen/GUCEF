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

#ifndef GUCEF_INPUT_CGAMEPADMAPPINGELEMENT_H
#define GUCEF_INPUT_CGAMEPADMAPPINGELEMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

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
 *  One element of a gamepad mapping line: which raw control of the device (button, axis or hat bit) feeds which
 *  control of the standard layout (button or axis), with the half-axis ranges and the inversion of the text format.
 */
class GUCEF_INPUT_PUBLIC_CPP CGamepadMappingElement
{
    public:

    enum ETargetKind
    {
        TARGETKIND_BUTTON = 0   ,   /**< index = EGamepadButton */
        TARGETKIND_AXIS             /**< index = EGamepadAxis */
    };

    enum ESourceKind
    {
        SOURCEKIND_BUTTON = 0   ,   /**< b<index> */
        SOURCEKIND_AXIS         ,   /**< a<index> */
        SOURCEKIND_HAT              /**< h<index>.<mask> */
    };

    /** The part of an axis a source reads or a target writes */
    enum ERange
    {
        RANGE_FULL = 0      ,
        RANGE_POSITIVE      ,   /**< "+": 0..1 */
        RANGE_NEGATIVE          /**< "-": 0..-1 */
    };

    CGamepadMappingElement( void );

    void SetTarget( ETargetKind kind, UInt32 index, ERange range );
    ETargetKind GetTargetKind( void ) const;
    UInt32 GetTargetIndex( void ) const;
    ERange GetTargetRange( void ) const;

    void SetSource( ESourceKind kind, UInt32 index, ERange range, bool inverted, UInt32 hatMask );
    ESourceKind GetSourceKind( void ) const;
    UInt32 GetSourceIndex( void ) const;
    ERange GetSourceRange( void ) const;
    bool IsSourceInverted( void ) const;

    /** For hats: 1 up, 2 right, 4 down, 8 left */
    UInt32 GetHatMask( void ) const;

    private:

    ETargetKind m_targetKind;
    UInt32 m_targetIndex;
    ERange m_targetRange;
    ESourceKind m_sourceKind;
    UInt32 m_sourceIndex;
    ERange m_sourceRange;
    bool m_sourceInverted;
    UInt32 m_hatMask;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CGAMEPADMAPPINGELEMENT_H ? */
