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

#ifndef GUCEF_INPUT_CINPUTVALUE_H
#define GUCEF_INPUT_CINPUTVALUE_H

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The shape of the value an action produces
 */
enum EInputValueType
{
    INPUTVALUETYPE_BOOL = 0 ,   /**< on or off, stored as 0 or 1 in x */
    INPUTVALUETYPE_AXIS1D   ,   /**< one axis, in x */
    INPUTVALUETYPE_AXIS2D   ,   /**< two axes, in x and y */
    INPUTVALUETYPE_AXIS3D       /**< three axes, in x, y and z */
};
typedef enum EInputValueType TInputValueType;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The value of a control or an action: up to three components.
 *  A one dimensional value lives in x, a two dimensional value in x and y.
 *  The components that a value does not use are zero.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputValue
{
    public:

    CInputValue( void );

    explicit CInputValue( const Float32 x );

    CInputValue( const Float32 x, const Float32 y );

    CInputValue( const Float32 x, const Float32 y, const Float32 z );

    Float32 GetX( void ) const;

    Float32 GetY( void ) const;

    Float32 GetZ( void ) const;

    void Set( const Float32 x, const Float32 y = 0.0f, const Float32 z = 0.0f );

    /** Component 0 is x, 1 is y, 2 is z, anything else is zero */
    Float32 GetComponent( const UInt32 index ) const;

    /** Component 0 is x, 1 is y, 2 is z, other indices are ignored */
    void SetComponent( const UInt32 index, const Float32 value );

    Float32 GetMagnitudeSquared( void ) const;

    Float32 GetMagnitude( void ) const;

    /** Whether any component is not zero */
    bool IsNonZero( void ) const;

    /**
     *  Zeroes the components beyond the given number of dimensions.
     *  A dimension of 1 keeps x, 2 keeps x and y, 3 keeps all.
     */
    CInputValue Reshape( const UInt32 dimensions ) const;

    /** Converts the value to the given type: bool becomes 0 or 1, the others are reshaped */
    CInputValue ConvertTo( const TInputValueType valueType ) const;

    /** The number of dimensions of a value type, bool counts as one */
    static UInt32 GetDimensions( const TInputValueType valueType );

    CInputValue operator+( const CInputValue& other ) const;

    bool operator==( const CInputValue& other ) const;

    bool operator!=( const CInputValue& other ) const;

    private:

    Float32 m_x;
    Float32 m_y;
    Float32 m_z;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTVALUE_H ? */
