/*
 *  assetpluginUNREAL: CurveFloat, CurveVector, CurveLinearColor and the curves of a CurveLinearColorAtlas as curves of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#include "assetpluginUNREAL_CUnrealArchiveReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#include "assetpluginUNREAL_CUnrealCurveConverter.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef ASSETCONVERTER::CAssetCurve TCurve;

/** FRealCurve::DefaultValue when it is not set (MAX_flt): the evaluation then takes the default of the caller */
static const Float64 UnsetDefaultValue = 3.402823466e+38;

/** ERichCurveInterpMode, ERichCurveTangentMode, ERichCurveTangentWeightMode and ERichCurveExtrapolation in their numeric order */
static const char* const InterpModeNames[] = { "RCIM_Linear", "RCIM_Constant", "RCIM_Cubic", "RCIM_None" };
static const char* const TangentModeNames[] = { "RCTM_Auto", "RCTM_User", "RCTM_Break", "RCTM_None", "RCTM_SmartAuto" };
static const char* const WeightModeNames[] = { "RCTWM_WeightedNone", "RCTWM_WeightedArrive", "RCTWM_WeightedLeave", "RCTWM_WeightedBoth" };
static const char* const ExtrapolationNames[] = { "RCCE_Cycle", "RCCE_CycleWithOffset", "RCCE_Oscillate", "RCCE_Linear", "RCCE_Constant", "RCCE_None" };

/** The colour adjustments of a CurveLinearColor and their defaults (UCurveLinearColor) */
static const char* const AdjustNames[] = { "AdjustHue", "AdjustSaturation", "AdjustBrightness", "AdjustBrightnessCurve", "AdjustVibrance", "AdjustMinAlpha", "AdjustMaxAlpha" };
static const Float64 AdjustDefaults[] = { 0.0, 1.0, 1.0, 1.0, 0.0, 0.0, 1.0 };

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The value of an enumerator text without the prefix of its enumeration: ERichCurveInterpMode::RCIM_Cubic and RCIM_Cubic are the same */
static CORE::CString
EnumValue( const CORE::CString& text )
{GUCEF_TRACE;

    const Int32 at = text.HasSubstr( "::" );
    return at >= 0 ? text.SubstrFromRange( (UInt32) at + 2, text.Length() ) : text;
}

/*-------------------------------------------------------------------------*/

/** The number of an enumerator given as a number or as a name; 'fallback' when it is not stored, -1 for a name that is not known */
static Int32
EnumNumber( const CORE::CVariant& value, const char* const* names, UInt32 count, Int32 fallback )
{GUCEF_TRACE;

    if ( value.IsNULLOrEmpty() )
        return fallback;
    const CORE::CString text = EnumValue( value.AsString() );
    for ( UInt32 i=0; i<count; ++i )
        if ( text == names[ i ] )
            return (Int32) i;
    if ( text.IsNULLOrEmpty() || !( ( text[ 0 ] >= '0' && text[ 0 ] <= '9' ) || '-' == text[ 0 ] ) )
        return -1;
    return value.AsInt32( -1, true );
}

/*-------------------------------------------------------------------------*/

/** A member of a key: the attribute of the native form (lower case first letter) or the child of the tagged form */
static const CORE::CVariant&
KeyMember( const CORE::CDataNode& key, const char* nativeName, const char* taggedName )
{GUCEF_TRACE;

    const CORE::CDataNode::TKeyValuePair* attribute = key.GetAttribute( CORE::CString( nativeName ) );
    if ( GUCEF_NULL != attribute )
        return attribute->second;
    const CORE::CDataNode* child = key.FindChild( taggedName );
    return GUCEF_NULL != child ? child->GetValue() : CORE::CVariant::Empty;
}

/*-------------------------------------------------------------------------*/

/**
 *  A channel from an FRichCurve node (NULL: a curve that is not stored, which has no keys and no default value).
 *  'fallback' is the value of the caller of the evaluation for a channel without keys and without a set DefaultValue.
 */
static bool
ReadChannel( const CORE::CDataNode* curve, const CORE::CString& channelName, Float32 fallback, bool alpha, TCurve::SChannel& out, CORE::CString& problem )
{GUCEF_TRACE;

    out = TCurve::SChannel();
    out.defaultValue = fallback;
    if ( GUCEF_NULL == curve )
        return true;

    const CORE::CDataNode* keys = curve->FindChild( "Keys" );
    for ( const CORE::CDataNode* key = GUCEF_NULL != keys ? keys->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != key; key = key->GetNext() )
    {
        TCurve::SKey value;
        value.time = KeyMember( *key, "time", "Time" ).AsFloat32( 0.0f, true );
        value.value = KeyMember( *key, "value", "Value" ).AsFloat32( 0.0f, true );
        value.arriveTangent = KeyMember( *key, "arriveTangent", "ArriveTangent" ).AsFloat32( 0.0f, true );
        value.leaveTangent = KeyMember( *key, "leaveTangent", "LeaveTangent" ).AsFloat32( 0.0f, true );
        const Int32 interp = EnumNumber( KeyMember( *key, "interpMode", "InterpMode" ), InterpModeNames, 4, 0 );
        const Int32 tangent = EnumNumber( KeyMember( *key, "tangentMode", "TangentMode" ), TangentModeNames, 5, 0 );
        const Int32 weight = EnumNumber( KeyMember( *key, "tangentWeightMode", "TangentWeightMode" ), WeightModeNames, 4, 0 );
        switch ( interp )
        {
            case 0 : value.interpolation = TCurve::INTERPOLATION_LINEAR; break;
            case 1 : value.interpolation = TCurve::INTERPOLATION_CONSTANT; break;
            case 2 : value.interpolation = TCurve::INTERPOLATION_CUBIC; break;
            default :
                problem = "the " + channelName + " curve has a key with the interpolation RCIM_None: its evaluation by the engine is not verified";
                return false;
        }
        // the evaluation uses the stored tangents whatever the mode; smart auto tangents are auto tangents that the editor computed
        switch ( tangent )
        {
            case 1 : value.tangentMode = TCurve::TANGENTMODE_USER; break;
            case 2 : value.tangentMode = TCurve::TANGENTMODE_BREAK; break;
            case 3 : value.tangentMode = TCurve::TANGENTMODE_NONE; break;
            default : value.tangentMode = TCurve::TANGENTMODE_AUTO; break;
        }
        if ( 0 != weight )
        {
            problem = "the " + channelName + " curve has a key with weighted tangents (" + CORE::CString( weight > 0 && weight < 4 ? WeightModeNames[ weight ] : "an unknown weight mode" ) +
                      "): the handle length rule of the engine is not verified";
            return false;
        }
        out.keys.push_back( value );
    }

    for ( UInt32 side=0; side<2; ++side )
    {
        const CORE::CDataNode* mode = curve->FindChild( 0 == side ? "PreInfinityExtrap" : "PostInfinityExtrap" );
        const Int32 extrapolation = GUCEF_NULL != mode ? EnumNumber( mode->GetValue(), ExtrapolationNames, 6, 4 ) : 4;
        TCurve::EExtrapolation& target = 0 == side ? out.preInfinity : out.postInfinity;
        switch ( extrapolation )
        {
            case 0 : target = TCurve::EXTRAPOLATION_CYCLE; break;
            case 1 : target = TCurve::EXTRAPOLATION_CYCLEWITHOFFSET; break;
            case 2 : target = TCurve::EXTRAPOLATION_OSCILLATE; break;
            case 4 : target = TCurve::EXTRAPOLATION_CONSTANT; break;
            default :
                problem = "the " + channelName + " curve has the " + CORE::CString( 0 == side ? "pre" : "post" ) + " infinity extrapolation " +
                          CORE::CString( extrapolation >= 0 && extrapolation < 6 ? ExtrapolationNames[ extrapolation ] : "of an unknown value" ) +
                          ": its evaluation by the engine is not verified";
                return false;
        }
    }

    // the alpha of a colour curve without keys is 1 whatever its default; else a set DefaultValue
    const CORE::CDataNode* defaultValue = curve->FindChild( "DefaultValue" );
    if ( !( alpha && out.keys.empty() ) && GUCEF_NULL != defaultValue )
    {
        const Float64 stored = defaultValue->GetValue().AsFloat64( UnsetDefaultValue, true );
        if ( stored < UnsetDefaultValue * 0.999999 )
            out.defaultValue = (Float32) stored;
    }
    if ( !out.IsValid( problem ) )
    {
        problem = "the " + channelName + " curve: " + problem;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The node of the curve of the static array element 'index' of the property (FloatCurves[ index ]); NULL when it is not stored */
static const CORE::CDataNode*
FindElement( const CORE::CDataNode& root, const char* name, Int32 index )
{GUCEF_TRACE;

    for ( const CORE::CDataNode* child = root.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        if ( child->GetName() == name && child->GetAttributeValue( "index" ).AsInt32( 0, true ) == index )
            return child;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The top level export of the class kind whose object path is the one asked for; -1 when none */
static Int32
FindTopExport( const CUnrealPackage& package, const CORE::CString& objectPath, bool (*isKind)( const CORE::CString& ) )
{GUCEF_TRACE;

    for ( size_t e=0; e<package.GetExports().size(); ++e )
    {
        if ( package.GetExports()[ e ].outerIndex.IsNull() && isKind( package.GetClassName( package.GetExports()[ e ] ) ) &&
             package.GetExportPath( (UInt32) e ) == objectPath )
            return (Int32) e;
    }
    return -1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealCurveConverter::IsCurveClass( const CORE::CString& className )
{GUCEF_TRACE;

    return "CurveFloat" == className || "CurveVector" == className || "CurveLinearColor" == className;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealCurveConverter::Read( CUnrealPackage& package, UInt32 exportIndex, ASSETCONVERTER::CAssetCurve& curve, CORE::CString& problem )
{GUCEF_TRACE;

    curve = ASSETCONVERTER::CAssetCurve();
    if ( exportIndex >= package.GetExports().size() )
    {
        problem = "the export index is out of range";
        return false;
    }
    const CORE::CString className = package.GetClassName( package.GetExports()[ exportIndex ] );
    if ( !IsCurveClass( className ) )
    {
        problem = "the export is a " + className + ", not a curve";
        return false;
    }
    CUnrealArchiveReader reader;
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !package.OpenExportRange( exportIndex, reader ) || !properties.ReadExport( reader, root, className ) )
    {
        problem = "the properties of the " + className + " cannot be read";
        return false;
    }

    curve.name = package.GetExportPath( exportIndex );
    curve.source = "unreal";
    if ( "CurveFloat" == className )
    {
        // UCurveFloat::GetFloatValue evaluates FloatCurve with the default 0
        TCurve::SChannel channel;
        if ( !ReadChannel( root.FindChild( "FloatCurve" ), "float", 0.0f, false, channel, problem ) )
            return false;
        curve.channels.push_back( channel );
        return true;
    }

    static const char* const channelNames[] = { "red", "green", "blue", "alpha" };
    static const char* const vectorNames[] = { "x", "y", "z" };
    const bool colour = "CurveLinearColor" == className;
    const UInt32 count = colour ? 4 : 3;
    for ( UInt32 c=0; c<count; ++c )
    {
        TCurve::SChannel channel;
        const bool alpha = colour && 3 == c;
        if ( !ReadChannel( FindElement( root, "FloatCurves", (Int32) c ), colour ? channelNames[ c ] : vectorNames[ c ], alpha ? 1.0f : 0.0f, alpha, channel, problem ) )
            return false;
        curve.channels.push_back( channel );
    }
    if ( colour )
    {
        for ( UInt32 a=0; a<7; ++a )
        {
            const CORE::CDataNode* adjust = root.FindChild( AdjustNames[ a ] );
            if ( GUCEF_NULL != adjust && adjust->GetValue().AsFloat64( AdjustDefaults[ a ], true ) != AdjustDefaults[ a ] )
            {
                problem = "the colour adjustment " + CORE::CString( AdjustNames[ a ] ) + " " + CORE::ToString( adjust->GetValue().AsFloat64( AdjustDefaults[ a ], true ) ) +
                          " is not the default " + CORE::ToString( AdjustDefaults[ a ] ) + ": the order in which the engine applies the adjustments is not verified";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealCurveConverter::FindCurve( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& objectPath )
{GUCEF_TRACE;

    for ( size_t c=0; c<scene.m_curves.size(); ++c )
        if ( scene.m_curves[ c ].name == objectPath )
            return (Int32) c;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealCurveConverter::AddToScene( CUnrealPackage& package                     ,
                                   UInt32 exportIndex                          ,
                                   ASSETCONVERTER::CAssetScene& scene          ,
                                   ASSETCONVERTER::CConversionReport& report   ,
                                   Int32& curveIndex                           )
{GUCEF_TRACE;

    curveIndex = -1;
    if ( exportIndex >= package.GetExports().size() )
        return false;
    const CORE::CString objectPath = package.GetExportPath( exportIndex );
    curveIndex = FindCurve( scene, objectPath );
    if ( curveIndex >= 0 )
        return true;

    ASSETCONVERTER::CAssetCurve curve;
    CORE::CString problem;
    if ( !Read( package, exportIndex, curve, problem ) )
    {
        report.AddSkipped( "unreal", objectPath, "The curve is not converted: " + problem );
        return false;
    }
    UInt32 keys = 0;
    for ( size_t c=0; c<curve.channels.size(); ++c )
        keys += (UInt32) curve.channels[ c ].keys.size();
    scene.m_curves.push_back( curve );
    curveIndex = (Int32) scene.m_curves.size() - 1;
    report.AddInfo( "unreal", objectPath, "Curve: " + CORE::UInt32ToString( (UInt32) curve.channels.size() ) + " channel(s), " + CORE::UInt32ToString( keys ) + " key(s)" );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealCurveConverter::AddCurveOfPath( const CORE::CString& objectPath               ,
                                       const CUnrealObjectPathResolver& resolver     ,
                                       ASSETCONVERTER::CAssetScene& scene            ,
                                       ASSETCONVERTER::CConversionReport& report     )
{GUCEF_TRACE;

    if ( objectPath.IsNULLOrEmpty() )
        return -1;
    const Int32 known = FindCurve( scene, objectPath );
    if ( known >= 0 )
        return known;
    CORE::CString vfsPath;
    if ( !resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
    {
        report.AddInfo( "unreal", objectPath, "The curve is not in the pack: it is not converted" );
        return -1;
    }
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        report.AddWarning( "unreal", objectPath, "The package of the curve cannot be read: " + package.GetError() );
        return -1;
    }
    const Int32 exportIndex = FindTopExport( package, objectPath, &CUnrealCurveConverter::IsCurveClass );
    if ( exportIndex < 0 )
    {
        report.AddWarning( "unreal", objectPath, "The package holds no curve of that object path" );
        return -1;
    }
    Int32 curveIndex = -1;
    AddToScene( package, (UInt32) exportIndex, scene, report, curveIndex );
    return curveIndex;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealCurveConverter::AddAtlasCurves( CUnrealPackage& package                       ,
                                       UInt32 exportIndex                            ,
                                       const CUnrealObjectPathResolver& resolver     ,
                                       ASSETCONVERTER::CAssetScene& scene            ,
                                       ASSETCONVERTER::CConversionReport& report     )
{GUCEF_TRACE;

    if ( exportIndex >= package.GetExports().size() )
        return 0;
    const CORE::CString objectPath = package.GetExportPath( exportIndex );
    CUnrealArchiveReader reader;
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !package.OpenExportRange( exportIndex, reader ) || !properties.ReadExport( reader, root, "CurveLinearColorAtlas" ) )
    {
        report.AddWarning( "unreal", objectPath, "The properties of the curve atlas cannot be read: its curves are not converted" );
        return 0;
    }
    UInt32 added = 0;
    const CORE::CDataNode* curves = root.FindChild( "GradientCurves" );
    for ( const CORE::CDataNode* row = GUCEF_NULL != curves ? curves->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != row; row = row->GetNext() )
    {
        const CORE::CString curvePath = row->GetAttributeValue( "path" ).AsString( CORE::CString::Empty, true );
        if ( AddCurveOfPath( curvePath, resolver, scene, report ) >= 0 )
            ++added;
    }
    return added;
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
