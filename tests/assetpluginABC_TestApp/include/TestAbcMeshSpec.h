/*
 *  assetpluginABC_TestApp: what a synthetic shape holds: points, faces and the parameters of its surface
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

#ifndef GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCMESHSPEC_H
#define GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCMESHSPEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCPROPERTY_H
#include "TestAbcProperty.h"
#define GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCPROPERTY_H
#endif /* GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCPROPERTY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A geometry parameter of a shape (normals, texture coordinates, colours): the values of every sample, the number of
 *  numbers of a value, the scope ("con", "uni", "var", "vtx" or "fvr"; empty for none) and the indices, when the parameter
 *  is indexed. Plain data for the writer: the fields are public.
 */
class CTestAbcParamSpec
{
    public:

    GUCEF::CORE::CString name;
    GUCEF::UInt32 extent;
    GUCEF::CORE::CString scope;
    GUCEF::vector< GUCEF::vector< GUCEF::Float64 > > values;
    GUCEF::vector< GUCEF::Float64 > indices;
    CTestAbcProperty::EPod pod;

    CTestAbcParamSpec( void )
        : name()
        , extent( 1 )
        , scope()
        , values()
        , indices()
        , pod( CTestAbcProperty::POD_FLOAT32 )
    {
    }

    bool IsUsed( void ) const
    {
        return !values.empty();
    }
};

/**
 *  A polygon mesh or subdivision surface: the positions of every sample, the corner counts of the faces and the point of every
 *  corner (one list for every sample, or one for all), and the parameters. Plain data for the writer: the fields are public.
 */
class CTestAbcMeshSpec
{
    public:

    GUCEF::vector< GUCEF::vector< GUCEF::Float64 > > positions;
    GUCEF::vector< GUCEF::vector< GUCEF::Float64 > > faceCounts;
    GUCEF::vector< GUCEF::vector< GUCEF::Float64 > > faceIndices;
    CTestAbcParamSpec normals;
    CTestAbcParamSpec uvs;
    GUCEF::vector< CTestAbcParamSpec > arbitrary;   /**< written below .arbGeomParams: more texture coordinates, colours, anything else */
    GUCEF::UInt32 timeSampling;
    CTestAbcProperty::EPod positionPod;
    GUCEF::CORE::CString scheme;                    /**< subdivision surfaces only */
    GUCEF::vector< GUCEF::Float64 > creaseIndices;
    GUCEF::vector< GUCEF::Float64 > holes;

    CTestAbcMeshSpec( void )
        : positions()
        , faceCounts()
        , faceIndices()
        , normals()
        , uvs()
        , arbitrary()
        , timeSampling( 0 )
        , positionPod( CTestAbcProperty::POD_FLOAT32 )
        , scheme( "catmull-clark" )
        , creaseIndices()
        , holes()
    {
    }
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCMESHSPEC_H ? */
