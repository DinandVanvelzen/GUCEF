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

#ifndef GUCEF_BEHAVETREE_CENVQUERYINSTANCE_H
#define GUCEF_BEHAVETREE_CENVQUERYINSTANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTRANDOMSTREAM_H
#include "gucefMATH_CTRandomStream.h"
#define GUCEF_MATH_CTRANDOMSTREAM_H
#endif /* GUCEF_MATH_CTRANDOMSTREAM_H ? */

#ifndef GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H
#include "gucefBEHAVETREE_CEnvQueryDefinition.h"
#define GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CIENVQUERYWORLD_H
#include "gucefBEHAVETREE_CIEnvQueryWorld.h"
#define GUCEF_BEHAVETREE_CIENVQUERYWORLD_H
#endif /* GUCEF_BEHAVETREE_CIENVQUERYWORLD_H ? */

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
 *  A run of an environment query for one querier.
 *
 *  The options are tried in the order of the definition. An option generates its items, each test filters or scores them,
 *  and the first option that keeps at least one item gives the result. The run mode of the definition says which of the
 *  items are returned: all, the best, a random one, or a random one of the best 5 or 25 percent. The items of the
 *  result are ordered by score, highest first. The numbers of the generators and tests that name a query parameter use
 *  its value from SetParameter() or else the value of the definition.
 *  The world has to stay alive as long as the instance. The instance is used by one thread at a time.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CEnvQueryInstance
{
    public:

    /** @param randomSeed seeds the random choice of the run modes */
    CEnvQueryInstance( const CEnvQueryDefinition& definition, const CIEnvQueryWorld& world, const UInt64 randomSeed );

    ~CEnvQueryInstance();

    void SetQuerierLocation( const MATH::TFloat32Vector3D& location );

    const MATH::TFloat32Vector3D& GetQuerierLocation( void ) const;

    void SetParameter( const CString& name, const Float32 value );

    /**
     *  Runs the query.
     *  @return false when no option kept an item, the result is empty then
     */
    bool Run( void );

    /** The items that the last run returned */
    const TEnvQueryItemVector& GetResults( void ) const;

    /** The item with the highest score of the result, GUCEF_NULL when the result is empty */
    const CEnvQueryItem* GetBestItem( void ) const;

    /** The index in the definition of the option that gave the result of the last run, -1 for none */
    Int32 GetSelectedOption( void ) const;

    /** The number of items that the generator of the option of the last run made, before the tests */
    UInt32 GetGeneratedItemCount( void ) const;

    private:

    CEnvQueryInstance( const CEnvQueryInstance& src );              /**< not implemented, no need */
    CEnvQueryInstance& operator=( const CEnvQueryInstance& src );   /**< not implemented, no need */

    MATH::TFloat32Vector3D GetContextLocation( const TEnvQueryContextType context, const MATH::TFloat32Vector3D& location ) const;
    void GenerateItems( const CEnvQueryGeneratorDefinition& generator, TEnvQueryItemVector& items ) const;
    void GenerateGrid( const MATH::TFloat32Vector3D& center, const Float32 halfSize, const Float32 space, TEnvQueryItemVector& items ) const;
    void GenerateRing( const MATH::TFloat32Vector3D& center, const Float32 radius, const Int32 pointCount, const Float32 arcDirection, const Float32 arcAngle, const Float32 offsetDegrees, TEnvQueryItemVector& items ) const;
    void ApplyTest( const CEnvQueryTestDefinition& test, TEnvQueryItemVector& items ) const;
    void SelectResults( TEnvQueryItemVector& items );

    CEnvQueryDefinition m_definition;
    const CIEnvQueryWorld* m_world;
    MATH::TFloat32Vector3D m_querierLocation;
    CEnvQueryFloatValue::TParameterMap m_parameters;
    MATH::CRandomStream m_random;
    TEnvQueryItemVector m_results;
    Int32 m_selectedOption;
    UInt32 m_generatedItemCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CENVQUERYINSTANCE_H ? */
