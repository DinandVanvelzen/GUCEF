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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#include "assetpluginUNREAL_CUnrealEnvQueryReader.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealEnvQueryReader::CUnrealEnvQueryReader( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver )
    : CUnrealAiAssetReader( package, resolver )
    , m_classCounts()
    , m_unsupportedClassCounts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealEnvQueryReader::~CUnrealEnvQueryReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CUnrealEnvQueryReader::TClassCountMap&
CUnrealEnvQueryReader::GetClassCounts( void ) const
{GUCEF_TRACE;

    return m_classCounts;
}

/*-------------------------------------------------------------------------*/

const CUnrealEnvQueryReader::TClassCountMap&
CUnrealEnvQueryReader::GetUnsupportedClassCounts( void ) const
{GUCEF_TRACE;

    return m_unsupportedClassCounts;
}

/*-------------------------------------------------------------------------*/

void
CUnrealEnvQueryReader::ReadFloatValue( const CORE::CDataNode& owner, const char* name, Float32 defaultValue, BEHAVETREE::CEnvQueryFloatValue& value )
{GUCEF_TRACE;

    value = BEHAVETREE::CEnvQueryFloatValue( defaultValue );
    const CORE::CDataNode* node = owner.FindChild( name );
    if ( GUCEF_NULL == node )
        return;
    const CUnrealObjectProperties props( owner );
    const CORE::CString defaultPath = CORE::CString( name ) + "/DefaultValue";
    if ( props.Has( defaultPath ) )
        value.SetValue( (Float32) props.GetDouble( defaultPath, defaultValue ) );
    else
    if ( 0 == node->GetNrOfDirectChildNodes() )
        value.SetValue( (Float32) props.GetDouble( name, defaultValue ) );

    UInt32 bindingExport = 0;
    CORE::CString className;
    CORE::CDataNode binding( "root" );
    if ( !ReadReferencedExport( node->FindChild( "DataBinding" ), bindingExport, className, binding ) )
        return;
    if ( "AIDataProvider_QueryParams" == className )
    {
        const CUnrealObjectProperties bindingProps( binding );
        const CORE::CString parameterName = bindingProps.GetString( "ParamName" );
        if ( !parameterName.IsNULLOrEmpty() && "None" != parameterName )
        {
            value = BEHAVETREE::CEnvQueryFloatValue( (Float32) bindingProps.GetDouble( "FloatValue", 0.0 ), parameterName );
            return;
        }
    }
    else
        AddNote( "The number " + CORE::CString( name ) + " is bound to a data provider of the class " + className + ", which is not converted: its default value is used" );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealEnvQueryReader::ReadIntValue( const CORE::CDataNode& owner, const char* name, Int32 defaultValue )
{GUCEF_TRACE;

    const CORE::CDataNode* node = owner.FindChild( name );
    if ( GUCEF_NULL == node )
        return defaultValue;
    const CUnrealObjectProperties props( owner );
    const CORE::CString defaultPath = CORE::CString( name ) + "/DefaultValue";
    Int32 result = defaultValue;
    if ( props.Has( defaultPath ) )
        result = props.GetInt32( defaultPath, defaultValue );
    else
    if ( 0 == node->GetNrOfDirectChildNodes() )
        result = props.GetInt32( name, defaultValue );

    UInt32 bindingExport = 0;
    CORE::CString className;
    CORE::CDataNode binding( "root" );
    if ( ReadReferencedExport( node->FindChild( "DataBinding" ), bindingExport, className, binding ) )
    {
        const CUnrealObjectProperties bindingProps( binding );
        if ( "AIDataProvider_QueryParams" == className )
        {
            result = bindingProps.GetInt32( "IntValue", 0 );
            AddNote( "The number " + CORE::CString( name ) + " is bound to the query parameter " + bindingProps.GetString( "ParamName" ) + ", which a whole number cannot follow: its value " + CORE::Int32ToString( result ) + " is used" );
        }
        else
            AddNote( "The number " + CORE::CString( name ) + " is bound to a data provider of the class " + className + ", which is not converted: its default value is used" );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealEnvQueryReader::ReadBoolValue( const CORE::CDataNode& owner, const char* name, bool defaultValue )
{GUCEF_TRACE;

    const CORE::CDataNode* node = owner.FindChild( name );
    if ( GUCEF_NULL == node )
        return defaultValue;
    const CUnrealObjectProperties props( owner );
    const CORE::CString defaultPath = CORE::CString( name ) + "/DefaultValue";
    if ( props.Has( defaultPath ) )
        return props.GetBool( defaultPath, defaultValue );
    if ( 0 == node->GetNrOfDirectChildNodes() )
        return props.GetBool( name, defaultValue );
    return defaultValue;
}

/*-------------------------------------------------------------------------*/

void
CUnrealEnvQueryReader::ReadContext( const CORE::CDataNode& owner, const char* name )
{GUCEF_TRACE;

    const CORE::CString context = GetNameOfReference( owner.FindChild( name ) );
    if ( !context.IsNULLOrEmpty() && "EnvQueryContext_Querier" != context )
    {
        AddNote( "The context " + context + " of " + CORE::CString( name ) + " is not converted: the querier is used" );
        ++m_unsupportedClassCounts[ context ];
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealEnvQueryReader::ReadGenerator( const CORE::CDataNode* reference, BEHAVETREE::CEnvQueryGeneratorDefinition& generator )
{GUCEF_TRACE;

    UInt32 generatorExport = 0;
    CORE::CString className;
    CORE::CDataNode properties( "root" );
    if ( !ReadReferencedExport( reference, generatorExport, className, properties ) )
    {
        AddNote( "The generator of an option cannot be read" + ( GetError().IsNULLOrEmpty() ? CORE::CString::Empty : ": " + GetError() ) );
        return false;
    }
    const CUnrealObjectProperties props( properties );
    BEHAVETREE::CEnvQueryFloatValue number;

    if ( "EnvQueryGenerator_Donut" == className )
    {
        generator.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_DONUT );
        ReadFloatValue( properties, "InnerRadius", 300.0f, number );
        generator.SetInnerRadius( number );
        ReadFloatValue( properties, "OuterRadius", 1000.0f, number );
        generator.SetOuterRadius( number );
        generator.SetRingCount( ReadIntValue( properties, "NumberOfRings", 3 ) );
        generator.SetPointsPerRing( ReadIntValue( properties, "PointsPerRing", 8 ) );
        ReadFloatValue( properties, "ArcAngle", 360.0f, number );
        generator.SetArcAngle( number.GetValue() );
        generator.SetSpiralPatternUsed( props.GetBool( "bUseSpiralPattern", false ) );
        ReadContext( properties, "Center" );
        if ( props.Has( "ArcDirection" ) && number.GetValue() < 360.0f )
            AddNote( "The arc direction of a donut generator is not converted: the arc is centered on the x axis" );
    }
    else
    if ( "EnvQueryGenerator_SimpleGrid" == className || "EnvQueryGenerator_PathingGrid" == className )
    {
        const bool isPathing = "EnvQueryGenerator_PathingGrid" == className;
        generator.SetGeneratorType( isPathing ? BEHAVETREE::ENVQUERYGENERATOR_PATHING_GRID : BEHAVETREE::ENVQUERYGENERATOR_SIMPLE_GRID );
        ReadFloatValue( properties, "GridSize", 500.0f, number );
        generator.SetGridSize( number );
        ReadFloatValue( properties, "SpaceBetween", 100.0f, number );
        generator.SetSpaceBetween( number );
        ReadContext( properties, "GenerateAround" );
        if ( isPathing )
        {
            ReadFloatValue( properties, "MaxDistance", 0.0f, number );
            generator.SetPathDistance( number );
        }
    }
    else
    if ( "EnvQueryGenerator_OnCircle" == className )
    {
        generator.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_ON_CIRCLE );
        ReadFloatValue( properties, "CircleRadius", 1000.0f, number );
        generator.SetCircleRadius( number );
        ReadFloatValue( properties, "SpaceBetween", 50.0f, number );
        generator.SetSpaceBetween( number );
        const bool isByNumberOfPoints = "ByNumberOfPoints" == StripEnum( props.GetString( "PointOnCircleSpacingMethod" ) );
        generator.SetNumberOfPoints( isByNumberOfPoints ? ReadIntValue( properties, "NumberOfPoints", 8 ) : 0 );
        ReadFloatValue( properties, "ArcAngle", 360.0f, number );
        generator.SetArcAngle( number.GetValue() );
        ReadContext( properties, "CircleCenter" );
        if ( props.Has( "ArcDirection" ) && number.GetValue() < 360.0f )
            AddNote( "The arc direction of a circle generator is not converted: the arc is centered on the x axis" );
    }
    else
    if ( "EnvQueryGenerator_ActorsOfClass" == className )
    {
        generator.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_ACTORS_OF_CLASS );
        generator.SetClassName( GetNameOfReference( properties.FindChild( "SearchedActorClass" ) ) );
        if ( props.GetBool( "GenerateOnlyActorsInRadius", false ) )
            AddNote( "The generator of actors of a class that keeps the actors in a radius is read as one that gives every actor of the class" );
    }
    else
    if ( "EnvQueryGenerator_CurrentLocation" == className )
    {
        generator.SetGeneratorType( BEHAVETREE::ENVQUERYGENERATOR_CURRENT_LOCATION );
        ReadContext( properties, "QueryContext" );
    }
    else
    {
        ++m_unsupportedClassCounts[ className ];
        AddNote( "The generator class " + className + " is not converted: its option is left out" );
        return false;
    }
    ++m_classCounts[ className ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealEnvQueryReader::ReadTestBase( const CORE::CDataNode& properties, bool isBoolean, BEHAVETREE::CEnvQueryTestDefinition& test )
{GUCEF_TRACE;

    const CUnrealObjectProperties props( properties );
    BEHAVETREE::CEnvQueryFloatValue number;

    const CORE::CString purpose = StripEnum( props.GetString( "TestPurpose" ) );
    if ( "Filter" == purpose )
        test.SetPurpose( BEHAVETREE::ENVQUERYPURPOSE_FILTER );
    else
    if ( "Score" == purpose )
        test.SetPurpose( BEHAVETREE::ENVQUERYPURPOSE_SCORE );
    else
        test.SetPurpose( BEHAVETREE::ENVQUERYPURPOSE_FILTER_AND_SCORE );

    // a test of a boolean value matches, a test of a number is a range, until the properties say otherwise
    const CORE::CString filterType = StripEnum( props.GetString( "FilterType" ) );
    if ( "Minimum" == filterType )
        test.SetFilterType( BEHAVETREE::ENVQUERYFILTER_MINIMUM );
    else
    if ( "Maximum" == filterType )
        test.SetFilterType( BEHAVETREE::ENVQUERYFILTER_MAXIMUM );
    else
    if ( "Range" == filterType )
        test.SetFilterType( BEHAVETREE::ENVQUERYFILTER_RANGE );
    else
    if ( "Match" == filterType || isBoolean )
        test.SetFilterType( BEHAVETREE::ENVQUERYFILTER_MATCH );
    else
        test.SetFilterType( BEHAVETREE::ENVQUERYFILTER_RANGE );

    test.SetMatchValue( ReadBoolValue( properties, "BoolValue", true ) );
    ReadFloatValue( properties, "FloatValueMin", 0.0f, number );
    test.SetMinValue( number );
    ReadFloatValue( properties, "FloatValueMax", 0.0f, number );
    test.SetMaxValue( number );

    const CORE::CString equation = StripEnum( props.GetString( "ScoringEquation" ) );
    if ( "InverseLinear" == equation )
        test.SetScoringEquation( BEHAVETREE::ENVQUERYSCORING_INVERSE_LINEAR );
    else
    if ( "Square" == equation )
        test.SetScoringEquation( BEHAVETREE::ENVQUERYSCORING_SQUARE );
    else
    if ( "Constant" == equation )
        test.SetScoringEquation( BEHAVETREE::ENVQUERYSCORING_CONSTANT );
    else
        test.SetScoringEquation( BEHAVETREE::ENVQUERYSCORING_LINEAR );

    ReadFloatValue( properties, "ScoringFactor", 1.0f, number );
    test.SetScoringFactor( number.GetValue() );

    const CORE::CString clampMin = StripEnum( props.GetString( "ClampMinType" ) );
    test.SetClampMinType( "SpecifiedValue" == clampMin ? BEHAVETREE::ENVQUERYCLAMP_SPECIFIED : ( "FilterThreshold" == clampMin ? BEHAVETREE::ENVQUERYCLAMP_FILTER_THRESHOLD : BEHAVETREE::ENVQUERYCLAMP_NONE ) );
    const CORE::CString clampMax = StripEnum( props.GetString( "ClampMaxType" ) );
    test.SetClampMaxType( "SpecifiedValue" == clampMax ? BEHAVETREE::ENVQUERYCLAMP_SPECIFIED : ( "FilterThreshold" == clampMax ? BEHAVETREE::ENVQUERYCLAMP_FILTER_THRESHOLD : BEHAVETREE::ENVQUERYCLAMP_NONE ) );
    ReadFloatValue( properties, "ScoreClampMin", 0.0f, number );
    test.SetClampMin( number.GetValue() );
    ReadFloatValue( properties, "ScoreClampMax", 0.0f, number );
    test.SetClampMax( number.GetValue() );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealEnvQueryReader::ReadTest( const CORE::CDataNode* reference, BEHAVETREE::CEnvQueryTestDefinition& test )
{GUCEF_TRACE;

    UInt32 testExport = 0;
    CORE::CString className;
    CORE::CDataNode properties( "root" );
    if ( !ReadReferencedExport( reference, testExport, className, properties ) )
    {
        AddNote( "A test of an option cannot be read" + ( GetError().IsNULLOrEmpty() ? CORE::CString::Empty : ": " + GetError() ) );
        return false;
    }
    const CUnrealObjectProperties props( properties );

    if ( "EnvQueryTest_Distance" == className )
    {
        test.SetTestType( BEHAVETREE::ENVQUERYTEST_DISTANCE );
        ReadTestBase( properties, false, test );
        ReadContext( properties, "DistanceTo" );
        const CORE::CString mode = StripEnum( props.GetString( "DistanceMode" ) );
        test.SetDistanceMode( "Distance2D" == mode ? BEHAVETREE::ENVQUERYDISTANCE_2D : ( "DistanceZ" == mode ? BEHAVETREE::ENVQUERYDISTANCE_Z : ( "DistanceAbsoluteZ" == mode ? BEHAVETREE::ENVQUERYDISTANCE_ABSOLUTE_Z : BEHAVETREE::ENVQUERYDISTANCE_3D ) ) );
    }
    else
    if ( "EnvQueryTest_Trace" == className )
    {
        test.SetTestType( BEHAVETREE::ENVQUERYTEST_TRACE );
        ReadTestBase( properties, true, test );
        ReadContext( properties, "Context" );
        BEHAVETREE::CEnvQueryFloatValue offset;
        ReadFloatValue( properties, "ItemHeightOffset", 0.0f, offset );
        test.SetHeightOffset( offset.GetValue() );
        BEHAVETREE::CEnvQueryFloatValue contextOffset;
        ReadFloatValue( properties, "ContextHeightOffset", 0.0f, contextOffset );
        if ( contextOffset.GetValue() != offset.GetValue() )
            AddNote( "A trace test raises the item by " + CORE::ToString( offset.GetValue() ) + " and the context by " + CORE::ToString( contextOffset.GetValue() ) + ": both are raised by the first" );
    }
    else
    if ( "EnvQueryTest_Pathfinding" == className )
    {
        const CORE::CString mode = StripEnum( props.GetString( "TestMode" ) );
        const bool isExistence = mode.IsNULLOrEmpty() || "PathExist" == mode;
        test.SetTestType( BEHAVETREE::ENVQUERYTEST_PATHFINDING );
        test.SetPathMode( isExistence ? BEHAVETREE::ENVQUERYPATH_EXISTS : BEHAVETREE::ENVQUERYPATH_LENGTH );
        ReadTestBase( properties, isExistence, test );
        ReadContext( properties, "Context" );
        if ( "PathCost" == mode )
            AddNote( "A pathfinding test of the path cost is read as a test of the path length" );
    }
    else
    {
        ++m_unsupportedClassCounts[ className ];
        AddNote( "The test class " + className + " is not converted: the test is left out" );
        return false;
    }
    ++m_classCounts[ className ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealEnvQueryReader::ReadOption( const CORE::CDataNode* reference, BEHAVETREE::CEnvQueryOptionDefinition& option )
{GUCEF_TRACE;

    UInt32 optionExport = 0;
    CORE::CString className;
    CORE::CDataNode properties( "root" );
    if ( !ReadReferencedExport( reference, optionExport, className, properties ) )
    {
        AddNote( "An option of the query cannot be read" + ( GetError().IsNULLOrEmpty() ? CORE::CString::Empty : ": " + GetError() ) );
        return false;
    }
    BEHAVETREE::CEnvQueryGeneratorDefinition generator;
    if ( !ReadGenerator( properties.FindChild( "Generator" ), generator ) )
        return false;
    option.SetGenerator( generator );

    const CORE::CDataNode* tests = properties.FindChild( "Tests" );
    if ( GUCEF_NULL != tests )
        for ( const CORE::CDataNode* element = tests->GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
        {
            BEHAVETREE::CEnvQueryTestDefinition test;
            if ( ReadTest( element, test ) )
                option.AddTest( test );
        }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealEnvQueryReader::Read( UInt32 exportIndex, BEHAVETREE::CEnvQueryDefinition& query )
{GUCEF_TRACE;

    SetError( CORE::CString::Empty );
    CORE::CDataNode root( "root" );
    if ( !ReadProperties( exportIndex, "EnvQuery", root ) )
        return false;

    query = BEHAVETREE::CEnvQueryDefinition( GetPackage().GetExports()[ exportIndex ].objectName );
    const CORE::CDataNode* options = root.FindChild( "Options" );
    if ( GUCEF_NULL != options )
        for ( const CORE::CDataNode* element = options->GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
        {
            BEHAVETREE::CEnvQueryOptionDefinition option;
            if ( ReadOption( element, option ) )
                query.AddOption( option );
        }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
