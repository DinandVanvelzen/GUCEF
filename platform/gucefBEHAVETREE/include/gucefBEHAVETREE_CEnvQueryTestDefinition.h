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

#ifndef GUCEF_BEHAVETREE_CENVQUERYTESTDEFINITION_H
#define GUCEF_BEHAVETREE_CENVQUERYTESTDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_BEHAVETREE_CENVQUERYFLOATVALUE_H
#include "gucefBEHAVETREE_CEnvQueryFloatValue.h"
#define GUCEF_BEHAVETREE_CENVQUERYFLOATVALUE_H
#endif /* GUCEF_BEHAVETREE_CENVQUERYFLOATVALUE_H ? */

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
 *  A test of an option of an environment query: it filters the items, scores them, or both.
 *
 *  - distance: the distance of the item to the context, measured as the distance mode says. Float value.
 *  - dot: the dot product of the direction from the context to the item and the direction of the test, both of length 1;
 *    the absolute value when dotAbsolute is set. Float value.
 *  - trace: whether nothing is in the way between the context and the item, both raised by the height offset; the
 *    parameters go to the world. Boolean value.
 *  - pathfinding: whether there is a path from the context to the item (boolean value), or the length of the path
 *    (float value, an item without a path has no value).
 *  A filter on a float value keeps the items between the minimum and the maximum as the filter type says, a filter on a
 *  boolean value keeps the items whose value is the match value. An item that has no value does not pass a filter.
 *  A score is the value normalized between the lowest and the highest value of the items that remain ( or the
 *  clamp values ), turned into a number by the scoring equation and multiplied by the scoring factor; for a boolean value
 *  the normalized value is 1 for the match value and 0 for the other. The scores of the tests add up.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CEnvQueryTestDefinition
{
    public:

    CEnvQueryTestDefinition( void );

    /** The kind of test */
    TEnvQueryTestType GetTestType( void ) const;

    void SetTestType( const TEnvQueryTestType value );

    /** The name of the test in the query */
    const CString& GetName( void ) const;

    void SetName( const CString& value );

    /** Whether the test filters, scores or does both */
    TEnvQueryTestPurpose GetPurpose( void ) const;

    void SetPurpose( const TEnvQueryTestPurpose value );

    /** How the filter uses the minimum, the maximum and the match value */
    TEnvQueryFilterType GetFilterType( void ) const;

    void SetFilterType( const TEnvQueryFilterType value );

    /** The lowest value that the filter keeps */
    const CEnvQueryFloatValue& GetMinValue( void ) const;

    void SetMinValue( const CEnvQueryFloatValue& value );

    /** The highest value that the filter keeps */
    const CEnvQueryFloatValue& GetMaxValue( void ) const;

    void SetMaxValue( const CEnvQueryFloatValue& value );

    /** The value of a boolean test that the filter and the score prefer */
    bool IsMatchValue( void ) const;

    void SetMatchValue( const bool value );

    /** How the normalized value becomes a score */
    TEnvQueryScoringEquation GetScoringEquation( void ) const;

    void SetScoringEquation( const TEnvQueryScoringEquation value );

    /** The weight of the score of the test */
    Float32 GetScoringFactor( void ) const;

    void SetScoringFactor( const Float32 value );

    /** Where the lowest value of the normalization comes from */
    TEnvQueryClampType GetClampMinType( void ) const;

    void SetClampMinType( const TEnvQueryClampType value );

    /** The lowest value of the normalization for the specified clamp type */
    Float32 GetClampMin( void ) const;

    void SetClampMin( const Float32 value );

    /** Where the highest value of the normalization comes from */
    TEnvQueryClampType GetClampMaxType( void ) const;

    void SetClampMaxType( const TEnvQueryClampType value );

    /** The highest value of the normalization for the specified clamp type */
    Float32 GetClampMax( void ) const;

    void SetClampMax( const Float32 value );

    /** The place the items are compared with */
    TEnvQueryContextType GetContextType( void ) const;

    void SetContextType( const TEnvQueryContextType value );

    /** The place for the context location */
    const MATH::TFloat32Vector3D& GetContextLocation( void ) const;

    void SetContextLocation( const MATH::TFloat32Vector3D& value );

    /** Distance: which distance is measured */
    TEnvQueryDistanceMode GetDistanceMode( void ) const;

    void SetDistanceMode( const TEnvQueryDistanceMode value );

    /** Dot: the direction that the direction to the item is compared with */
    const MATH::TFloat32Vector3D& GetDirection( void ) const;

    void SetDirection( const MATH::TFloat32Vector3D& value );

    /** Dot: true for the absolute value of the product */
    bool IsDotAbsolute( void ) const;

    void SetDotAbsolute( const bool value );

    /** Trace: how far the locations are raised */
    Float32 GetHeightOffset( void ) const;

    void SetHeightOffset( const Float32 value );

    /** Pathfinding: whether the test gives the existence or the length of the path */
    TEnvQueryPathMode GetPathMode( void ) const;

    void SetPathMode( const TEnvQueryPathMode value );

    /** Trace: the values that the world gets */
    const CORE::CDataNode& GetParameters( void ) const;

    void SetParameters( const CORE::CDataNode& value );


    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    bool operator==( const CEnvQueryTestDefinition& other ) const;

    bool operator!=( const CEnvQueryTestDefinition& other ) const;

    private:

    TEnvQueryTestType m_testType;
    CString m_name;
    TEnvQueryTestPurpose m_purpose;
    TEnvQueryFilterType m_filterType;
    CEnvQueryFloatValue m_minValue;
    CEnvQueryFloatValue m_maxValue;
    bool m_matchValue;
    TEnvQueryScoringEquation m_scoringEquation;
    Float32 m_scoringFactor;
    TEnvQueryClampType m_clampMinType;
    Float32 m_clampMin;
    TEnvQueryClampType m_clampMaxType;
    Float32 m_clampMax;
    TEnvQueryContextType m_contextType;
    MATH::TFloat32Vector3D m_contextLocation;
    TEnvQueryDistanceMode m_distanceMode;
    MATH::TFloat32Vector3D m_direction;
    bool m_dotAbsolute;
    Float32 m_heightOffset;
    TEnvQueryPathMode m_pathMode;
    CORE::CDataNode m_parameters;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CENVQUERYTESTDEFINITION_H ? */
