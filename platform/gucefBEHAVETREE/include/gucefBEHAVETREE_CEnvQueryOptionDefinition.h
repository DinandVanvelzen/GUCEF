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

#ifndef GUCEF_BEHAVETREE_CENVQUERYOPTIONDEFINITION_H
#define GUCEF_BEHAVETREE_CENVQUERYOPTIONDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CENVQUERYGENERATORDEFINITION_H
#include "gucefBEHAVETREE_CEnvQueryGeneratorDefinition.h"
#define GUCEF_BEHAVETREE_CENVQUERYGENERATORDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CENVQUERYGENERATORDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CENVQUERYTESTDEFINITION_H
#include "gucefBEHAVETREE_CEnvQueryTestDefinition.h"
#define GUCEF_BEHAVETREE_CENVQUERYTESTDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CENVQUERYTESTDEFINITION_H ? */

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
 *  An option of an environment query: a generator and the tests that its items go through.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CEnvQueryOptionDefinition
{
    public:

    typedef GUCEF::vector< CEnvQueryTestDefinition >    TTestVector;

    CEnvQueryOptionDefinition( void );

    explicit CEnvQueryOptionDefinition( const CEnvQueryGeneratorDefinition& generator );

    const CEnvQueryGeneratorDefinition& GetGenerator( void ) const;

    void SetGenerator( const CEnvQueryGeneratorDefinition& generator );

    void AddTest( const CEnvQueryTestDefinition& test );

    const TTestVector& GetTests( void ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    bool operator==( const CEnvQueryOptionDefinition& other ) const;

    bool operator!=( const CEnvQueryOptionDefinition& other ) const;

    private:

    CEnvQueryGeneratorDefinition m_generator;
    TTestVector m_tests;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CENVQUERYOPTIONDEFINITION_H ? */
