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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */


#include "gucefBEHAVETREE_CEnvQueryOptionDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEnvQueryOptionDefinition::CEnvQueryOptionDefinition( void )
    : m_generator()
    , m_tests()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEnvQueryOptionDefinition::CEnvQueryOptionDefinition( const CEnvQueryGeneratorDefinition& generator )
    : m_generator( generator )
    , m_tests()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CEnvQueryGeneratorDefinition&
CEnvQueryOptionDefinition::GetGenerator( void ) const
{GUCEF_TRACE;

    return m_generator;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryOptionDefinition::SetGenerator( const CEnvQueryGeneratorDefinition& generator )
{GUCEF_TRACE;

    m_generator = generator;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryOptionDefinition::AddTest( const CEnvQueryTestDefinition& test )
{GUCEF_TRACE;

    m_tests.push_back( test );
}

/*-------------------------------------------------------------------------*/

const CEnvQueryOptionDefinition::TTestVector&
CEnvQueryOptionDefinition::GetTests( void ) const
{GUCEF_TRACE;

    return m_tests;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryOptionDefinition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CORE::CDataNode* generatorNode = node.AddChild( "generator", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == generatorNode || !m_generator.Serialize( *generatorNode ) )
        return false;
    if ( m_tests.empty() )
        return true;

    CORE::CDataNode* testsNode = node.AddChild( "tests", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == testsNode )
        return false;
    for ( size_t i=0; i<m_tests.size(); ++i )
    {
        CORE::CDataNode* testNode = testsNode->AddChild( "test", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == testNode || !m_tests[ i ].Serialize( *testNode ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryOptionDefinition::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CEnvQueryOptionDefinition parsed;
    const CORE::CDataNode* generatorNode = node.FindChild( "generator" );
    if ( GUCEF_NULL == generatorNode || !parsed.m_generator.Deserialize( *generatorNode ) )
        return false;

    const CORE::CDataNode* testsNode = node.FindChild( "tests" );
    if ( GUCEF_NULL != testsNode )
    {
        for ( CORE::CDataNode::const_iterator i = testsNode->ConstBegin(); i != testsNode->ConstEnd(); ++i )
        {
            CEnvQueryTestDefinition test;
            if ( !test.Deserialize( *(*i) ) )
                return false;
            parsed.m_tests.push_back( test );
        }
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryOptionDefinition::operator==( const CEnvQueryOptionDefinition& other ) const
{GUCEF_TRACE;

    if ( m_generator != other.m_generator || m_tests.size() != other.m_tests.size() )
        return false;
    for ( size_t i=0; i<m_tests.size(); ++i )
        if ( m_tests[ i ] != other.m_tests[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryOptionDefinition::operator!=( const CEnvQueryOptionDefinition& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
