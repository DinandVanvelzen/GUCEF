/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CRIGLITERALPARSER_H
#define GUCEF_ANIMATION_CRIGLITERALPARSER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CRIGVALUE_H
#include "gucefANIMATION_CRigValue.h"
#define GUCEF_ANIMATION_CRIGVALUE_H
#endif /* GUCEF_ANIMATION_CRIGVALUE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the text forms of the literals of a rig program (the form the Unreal editor stores for the default of a pin):
 *  - bool: "true", "True", "false", "False", "1", "0";
 *  - number: "1.5", "-2", "1e-3";
 *  - vector: "(X=1.0,Y=2.0,Z=3.0)", also with the keys Pitch, Yaw, Roll (they are the components 0, 1, 2); a key that is
 *    left out keeps the value the output had;
 *  - quaternion: "(X=0,Y=0,Z=0,W=1)";
 *  - transform: "(Rotation=(X=0,Y=0,Z=0,W=1),Translation=(X=0,Y=0,Z=0),Scale3D=(X=1,Y=1,Z=1))";
 *  - item: "(Type=Bone,Name=\"pelvis\")", or the plain name "pelvis" (with or without quotes);
 *  - item list: "((Type=Bone,Name=\"a\"),(Type=Bone,Name=\"b\"))" or "(a,b)".
 *  Keys are not case sensitive. Every function allocates and belongs to binding. The functions return false for text
 *  that is not of the form; the output is then unchanged.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigLiteralParser
{
    public:

    static bool ParseBool( const CORE::CString& text, bool& value );

    static bool ParseNumber( const CORE::CString& text, Float64& value );

    static bool ParseVector( const CORE::CString& text, MATH::TFloat32Vector3D& value );

    static bool ParseQuaternion( const CORE::CString& text, MATH::TFloat32Quaternion& value );

    static bool ParseTransform( const CORE::CString& text, CRigValue::TTransform& value );

    /** The name of an item and its type name ("Bone" when the text names none) */
    static bool ParseItem( const CORE::CString& text, CORE::CString& name, CORE::CString& typeName );

    static bool ParseItemList( const CORE::CString& text, CORE::CString::StringVector& names );

    /** The type that a literal text reads as, for pins that have no type of their own: bool, number, vector, quaternion or transform */
    static bool GuessType( const CORE::CString& text, TRigValueType& type );

    /** Splits "(a=1,b=(c=2),3)" into its members on the commas of the first level: the key ("" when there is none) and the value text */
    static bool SplitStruct( const CORE::CString& text, CORE::CString::StringVector& keys, CORE::CString::StringVector& values );

    /** The text without the white space around it and without a pair of quotes around it */
    static CORE::CString Unquote( const CORE::CString& text );

    private:

    CRigLiteralParser( void );      /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGLITERALPARSER_H ? */
