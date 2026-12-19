/*
 *  gucefMATERIAL_TestApp: Tests of the parameter collection document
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MATERIAL_H
#include "gucefMATERIAL.h"
#define GUCEF_MATERIAL_H
#endif /* GUCEF_MATERIAL_H ? */

#include "TestMaterialSampler.h"
#include "TestMaterialSupport.h"
#include "TestMaterialParameterCollection.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::MATERIAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMaterialParameterCollectionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "MaterialParameterCollection" );

    GUCEF_TESTFW_TESTCASE( "MaterialParameterCollection: scalars and vectors are set, read and survive Serialize and Deserialize" )
    try
    {
        CMaterialParameterCollection collection;
        collection.name = "MPC_Wind";
        collection.SetScalar( "Intensity", 0.75f );
        const Float32 direction[ 4 ] = { 1.0f, 0.0f, -0.5f, 1.0f };
        collection.SetVector( "Direction", direction );

        Float32 scalar = -1.0f, vector[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( collection.GetScalar( "Intensity", scalar ) && Near( 0.75f, scalar ) );
        ASSERT_TRUE( collection.GetVector( "Direction", vector ) && Near( -0.5f, vector[ 2 ] ) );
        ASSERT_FALSE( collection.GetScalar( "Missing", scalar ) );
        ASSERT_TRUE( Near( 0.75f, scalar ) );                                       // unchanged when there is none
        ASSERT_FALSE( collection.GetVector( "Intensity", vector ) );

        CORE::CString problem;
        ASSERT_TRUE( collection.IsValid( problem ) );
        CORE::CDataNode node( "collection", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( collection.Serialize( node ) );
        ASSERT_TRUE( "gupmpc" == node.GetAttributeValueOrChildValueByName( "format" ).AsString() );

        CMaterialParameterCollection back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( "MPC_Wind" == back.name && 1 == back.scalars.size() && 1 == back.vectors.size() );
        ASSERT_TRUE( back.GetScalar( "Intensity", scalar ) && Near( 0.75f, scalar ) );
        ASSERT_TRUE( back.GetVector( "Direction", vector ) && Near( 1.0f, vector[ 0 ] ) && Near( 0.0f, vector[ 1 ] ) && Near( -0.5f, vector[ 2 ] ) && Near( 1.0f, vector[ 3 ] ) );

        // a name that is both a scalar and a vector is invalid
        back.SetVector( "Intensity", direction );
        ASSERT_FALSE( back.IsValid( problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialParameterCollection: a collection value drives a graph through the collection entry" )
    try
    {
        // graph: roughness = collection "MPC_Wind" . Intensity (a float entry)
        CMaterialGraph graph;
        const UInt32 entry = graph.AddCollection( "MPC_Wind", "Intensity", "float" );
        const Int32 node = graph.AddCollectionNode( entry );
        ASSERT_TRUE( node >= 0 );
        graph.outputs[ "roughness" ] = node;
        CORE::CString problem;
        ASSERT_TRUE( graph.Validate( problem ) );

        CTestSampler sampler;
        CMaterialGraphEvaluator evaluator( graph, sampler );
        Float32 out[ 4 ];
        UInt32 width = 0;
        ASSERT_TRUE( evaluator.Evaluate( "roughness", CMaterialGraphEvaluator::SContext(), out, width ) && Near( 0.0f, out[ 0 ] ) );     // the entry starts at its default
        const Float32 value = 0.75f;
        evaluator.SetCollectionValue( entry, &value, 1 );
        ASSERT_TRUE( evaluator.Evaluate( "roughness", CMaterialGraphEvaluator::SContext(), out, width ) && Near( 0.75f, out[ 0 ] ) );
        evaluator.SetCollectionValue( 7, &value, 1 );
        ASSERT_FALSE( evaluator.GetProblems().empty() );                            // an entry that is not there is a problem
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
