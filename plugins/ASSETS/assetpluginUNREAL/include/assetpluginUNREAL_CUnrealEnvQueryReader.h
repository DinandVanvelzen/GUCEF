/*
 *  assetpluginUNREAL: reader of the EnvQuery assets of Unreal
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVQUERYREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVQUERYREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H
#include "gucefBEHAVETREE_CEnvQueryDefinition.h"
#define GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H
#include "assetpluginUNREAL_CUnrealAiAssetReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads an EnvQuery export into a BEHAVETREE::CEnvQueryDefinition: the Options (each an EnvQueryOption sub object with its
 *  Generator and Tests).
 *
 *  Generators: EnvQueryGenerator_Donut (InnerRadius, OuterRadius, NumberOfRings, PointsPerRing, ArcAngle, bUseSpiralPattern, Center),
 *  _SimpleGrid (GridSize, SpaceBetween, GenerateAround), _OnCircle (CircleRadius, SpaceBetween, NumberOfPoints, the spacing method,
 *  ArcAngle, CircleCenter), _PathingGrid (the grid and its MaxDistance), _ActorsOfClass (SearchedActorClass) and _CurrentLocation.
 *  Tests: EnvQueryTest_Distance (DistanceTo, DistanceMode), _Trace (the context and the height offset of the item), _Pathfinding
 *  (Context, TestMode) with the properties of the test base class (TestPurpose, FilterType, BoolValue, FloatValueMin and
 *  FloatValueMax, ScoringEquation, ScoringFactor, the clamping).
 *
 *  A number of the engine is a struct with DefaultValue and a DataBinding: a binding to an AIDataProvider_QueryParams object makes
 *  the number take the query parameter ParamName, with FloatValue as the value when the query sets none. A context that is not
 *  the querier is read as the querier and noted. The defaults of the properties that the editor does not store are the defaults
 *  of the classes of the engine, which are the defaults of the definitions of gucefBEHAVETREE.
 *
 *  A generator or test of any other class cannot be expressed by the definition: the test is left out, an option whose generator is
 *  such a class is left out. Both are counted by class name, GetUnsupportedClassCounts(), and noted.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealEnvQueryReader : public CUnrealAiAssetReader
{
    public:

    typedef GUCEF::map< CORE::CString, UInt32 > TClassCountMap;

    CUnrealEnvQueryReader( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver );

    virtual ~CUnrealEnvQueryReader();

    bool Read( UInt32 exportIndex, BEHAVETREE::CEnvQueryDefinition& query );

    /** Every generator and test class that was read, with the number of objects of the class */
    const TClassCountMap& GetClassCounts( void ) const;

    /** The generator and test classes that were left out, with the number of objects of the class */
    const TClassCountMap& GetUnsupportedClassCounts( void ) const;

    private:

    bool ReadOption( const CORE::CDataNode* reference, BEHAVETREE::CEnvQueryOptionDefinition& option );

    bool ReadGenerator( const CORE::CDataNode* reference, BEHAVETREE::CEnvQueryGeneratorDefinition& generator );

    bool ReadTest( const CORE::CDataNode* reference, BEHAVETREE::CEnvQueryTestDefinition& test );

    /** A number of the engine that a query parameter can replace: the struct at 'name' of the owner, or a plain number */
    void ReadFloatValue( const CORE::CDataNode& owner, const char* name, Float32 defaultValue, BEHAVETREE::CEnvQueryFloatValue& value );

    Int32 ReadIntValue( const CORE::CDataNode& owner, const char* name, Int32 defaultValue );

    bool ReadBoolValue( const CORE::CDataNode& owner, const char* name, bool defaultValue );

    /** The context that a class reference names: the querier is the only one that the definition holds */
    void ReadContext( const CORE::CDataNode& owner, const char* name );

    void ReadTestBase( const CORE::CDataNode& properties, bool isBoolean, BEHAVETREE::CEnvQueryTestDefinition& test );

    private:

    TClassCountMap m_classCounts;
    TClassCountMap m_unsupportedClassCounts;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVQUERYREADER_H ? */
