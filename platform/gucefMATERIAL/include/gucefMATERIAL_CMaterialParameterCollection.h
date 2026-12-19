/*
 *  gucefMATERIAL: a collection of material parameters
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

#ifndef GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H
#define GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATERIAL_MACROS_H
#include "gucefMATERIAL_macros.h"
#define GUCEF_MATERIAL_MACROS_H
#endif /* GUCEF_MATERIAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A named set of scalar and vector values that many materials read and the game changes at run time (an Unreal
 *  MaterialParameterCollection: wind direction, wind intensity, snow, puddles). A material graph names a collection
 *  and one of its parameters (CMaterialGraph::collections); this holds the defaults. A value type; the cooked
 *  ".gupmpc" file is the object that Serialize() writes with "format": "gupmpc" and "version": 1.
 */
class GUCEF_MATERIAL_PUBLIC_CPP CMaterialParameterCollection
{
    public:

    /** A vector parameter: four floats */
    class GUCEF_MATERIAL_PUBLIC_CPP SVector
    {
        public:

        Float32 value[ 4 ];

        SVector( void );
        SVector( Float32 x, Float32 y, Float32 z, Float32 w );
    };

    typedef GUCEF::map< CORE::CString, Float32 > TScalarMap;
    typedef GUCEF::map< CORE::CString, SVector > TVectorMap;

    CORE::CString name;
    TScalarMap scalars;
    TVectorMap vectors;

    CMaterialParameterCollection( void );

    /** The default of a scalar; false (and 'value' unchanged) when there is none by that name */
    bool GetScalar( const CORE::CString& parameterName, Float32& value ) const;

    /** The default of a vector; false (and 'value' unchanged) when there is none by that name */
    bool GetVector( const CORE::CString& parameterName, Float32 value[ 4 ] ) const;

    void SetScalar( const CORE::CString& parameterName, Float32 value );
    void SetVector( const CORE::CString& parameterName, const Float32 value[ 4 ] );

    /** Whether a scalar and a vector share a name; 'problem' names it */
    bool IsValid( CORE::CString& problem ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes */
    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H ? */
