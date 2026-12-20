/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDVALUE_H
#define GUCEF_BEHAVETREE_CBLACKBOARDVALUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_CTEULERANGLES_H
#include "gucefMATH_CTEulerAngles.h"
#define GUCEF_MATH_CTEULERANGLES_H
#endif /* GUCEF_MATH_CTEULERANGLES_H ? */

#ifndef GUCEF_BEHAVETREE_ETYPES_H
#include "gucefBEHAVETREE_ETypes.h"
#define GUCEF_BEHAVETREE_ETYPES_H
#endif /* GUCEF_BEHAVETREE_ETYPES_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The value of one key of a blackboard. The type is fixed when the value is made, a value starts as not set.
 *  The value of an int or enum key is read and written as an integer. The values of string, name and class keys are
 *  read and written as a string. An object is the identifier that the game gives it.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBlackboardValue
{
    public:

    typedef MATH::CTEulerAngles< Float32 >      TRotator;

    CBlackboardValue( void );

    explicit CBlackboardValue( const TBlackboardKeyType keyType );

    TBlackboardKeyType GetKeyType( void ) const;

    bool IsSet( void ) const;

    /** Makes the value not set, the type stays */
    void Clear( void );

    Int32 GetInt( void ) const;
    void SetInt( const Int32 value );

    Float32 GetFloat( void ) const;
    void SetFloat( const Float32 value );

    bool GetBool( void ) const;
    void SetBool( const bool value );

    const CString& GetString( void ) const;
    void SetString( const CString& value );

    UInt64 GetObjectId( void ) const;
    void SetObjectId( const UInt64 objectId );

    const MATH::TFloat32Vector3D& GetVector( void ) const;
    void SetVector( const MATH::TFloat32Vector3D& value );

    const TRotator& GetRotator( void ) const;
    void SetRotator( const TRotator& value );

    /**
     *  Sets the value from its text form: a number, "true" or "false", or for a vector or rotator three numbers with commas or
     *  spaces between them, for a rotator the yaw, pitch and roll in degrees. @return false when the text is not a value of the type, the value then stays as it was
     */
    bool SetFromText( const CString& text );

    /** The text form that SetFromText() reads, empty when the value is not set */
    CString ToText( void ) const;

    /** True when both have the same type, the same set state and, when set, the same value */
    bool operator==( const CBlackboardValue& other ) const;

    bool operator!=( const CBlackboardValue& other ) const;

    private:

    TBlackboardKeyType m_keyType;
    bool m_isSet;
    Int32 m_int;
    Float32 m_float;
    bool m_bool;
    CString m_string;
    UInt64 m_objectId;
    MATH::TFloat32Vector3D m_vector;
    TRotator m_rotator;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBLACKBOARDVALUE_H ? */
