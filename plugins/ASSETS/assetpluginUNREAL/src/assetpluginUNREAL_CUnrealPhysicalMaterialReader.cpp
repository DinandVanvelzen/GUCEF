/*
 *  assetpluginUNREAL: physical materials of Unreal as physical materials of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#include "assetpluginUNREAL_CUnrealPhysicalMaterialReader.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const SourceName = "unreal";

/** The part of an enumerator text behind the scope: "EFrictionCombineMode::Min" gives "Min" */
CORE::CString
EnumeratorName( const CORE::CString& text )
{GUCEF_TRACE;

    const Int32 at = text.HasSubstr( "::" );
    return at >= 0 ? text.SubstrToIndex( (UInt32) at + 2, false ) : text;
}

/*-------------------------------------------------------------------------*/

/** The combine mode of the intermediate for the text of EFrictionCombineMode; Average for a text that is not known */
CORE::CString
CombineModeOf( const CORE::CString& text )
{GUCEF_TRACE;

    const CORE::CString name = EnumeratorName( text );
    if ( name.Equals( "Min", false ) || name.Equals( "Minimum", false ) )
        return "minimum";
    if ( name.Equals( "Max", false ) || name.Equals( "Maximum", false ) )
        return "maximum";
    if ( name.Equals( "Multiply", false ) )
        return "multiply";
    return "average";
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CUnrealPhysicalMaterialReader::EngineDefaultName = "DefaultPhysicalMaterial";

/*-------------------------------------------------------------------------*/

CUnrealPhysicalMaterialReader::CUnrealPhysicalMaterialReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealPhysicalMaterialReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealPhysicalMaterialReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CAssetPhysicalMaterial
CUnrealPhysicalMaterialReader::MakeEngineDefault( void )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetPhysicalMaterial material;
    material.name = EngineDefaultName;
    material.source = "unreal";
    return material;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPhysicalMaterialReader::Read( CUnrealPackage& package, UInt32 exportIndex, ASSETCONVERTER::CAssetPhysicalMaterial& out )
{GUCEF_TRACE;

    m_error.Clear();
    m_notes.clear();
    out = ASSETCONVERTER::CAssetPhysicalMaterial();
    if ( exportIndex >= package.GetExports().size() )
    {
        m_error = "the export of the physical material does not exist";
        return false;
    }
    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* root = cache.Get( package, (Int32) exportIndex );
    if ( GUCEF_NULL == root )
    {
        m_error = cache.GetError();
        return false;
    }
    const CUnrealObjectProperties p( *root );

    out.name = package.GetExports()[ exportIndex ].objectName;
    out.source = "unreal";
    const Float32 friction = (Float32) p.GetDouble( "Friction", 0.7 );
    const Float32 staticFriction = (Float32) p.GetDouble( "StaticFriction", 0.0 );
    out.dynamicFriction = friction;
    out.staticFriction = staticFriction > 0.0f ? staticFriction : friction;
    out.restitution = (Float32) p.GetDouble( "Restitution", 0.3 );
    // g/cm3 to kg/m3
    out.density = (Float32) ( p.GetDouble( "Density", 1.0 ) * 1000.0 );
    if ( p.GetBool( "bOverrideFrictionCombineMode", false ) )
        out.frictionCombine = CombineModeOf( p.GetString( "FrictionCombineMode" ) );
    if ( p.GetBool( "bOverrideRestitutionCombineMode", false ) )
        out.restitutionCombine = CombineModeOf( p.GetString( "RestitutionCombineMode" ) );
    const CORE::CString surface = EnumeratorName( p.GetString( "SurfaceType" ) );
    out.surfaceType = ( surface.IsNULLOrEmpty() || "SurfaceType_Default" == surface || "None" == surface ) ? CORE::CString::Empty : surface;

    if ( p.Has( "RaiseMassToPower" ) && p.GetDouble( "RaiseMassToPower", 0.75 ) != 0.75 )
        m_notes.push_back( "RaiseMassToPower " + CORE::DoubleToString( p.GetDouble( "RaiseMassToPower", 0.75 ) ) + " is not carried: the intermediate has no member for the mass scaling of destructibles" );
    if ( p.Has( "DestructibleDamageThresholdScale" ) && p.GetDouble( "DestructibleDamageThresholdScale", 1.0 ) != 1.0 )
        m_notes.push_back( "DestructibleDamageThresholdScale " + CORE::DoubleToString( p.GetDouble( "DestructibleDamageThresholdScale", 1.0 ) ) + " is not carried: the intermediate has no destruction data" );

    CORE::CString problem;
    if ( !out.IsValid( problem ) )
    {
        m_error = "the physical material is not valid: " + problem;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealPhysicalMaterialReader::AddReferenced( const CORE::CString& objectPath, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( objectPath.IsNULLOrEmpty() || "None" == objectPath || "0" == objectPath )
        return -1;

    const CORE::CString name = CUnrealObjectPathResolver::ObjectNameOf( objectPath );
    ASSETCONVERTER::CAssetPhysicalMaterial material;
    CORE::CString vfsPath;
    if ( !resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
    {
        if ( !name.Equals( EngineDefaultName, false ) )
        {
            report.AddWarning( SourceName, objectPath, "The physical material is not in the pack (engine or plugin content, or another pack): the collider has the default material of the physics engine" );
            return -1;
        }

        // the engine default is engine content: declared with the values of the engine class defaults, reported once
        material = CUnrealPhysicalMaterialReader::MakeEngineDefault();
        for ( size_t i=0; i<scene.m_physicalMaterials.size(); ++i )
            if ( scene.m_physicalMaterials[ i ].name == material.name && scene.m_physicalMaterials[ i ].HasSameValues( material ) )
                return (Int32) i;
        scene.m_physicalMaterials.push_back( material );
        report.AddInfo( SourceName, objectPath, "The engine default physical material is not in a pack: it is declared with the values of its class defaults (friction 0.7, restitution 0.3, density 1000 kg/m3)" );
        return (Int32) scene.m_physicalMaterials.size() - 1;
    }

    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        report.AddWarning( SourceName, objectPath, "The package of the physical material cannot be read: " + package.GetError() );
        return -1;
    }
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    Int32 found = -1;
    for ( size_t i=0; i<exports.size(); ++i )
    {
        if ( package.GetClassName( exports[ i ] ) != "PhysicalMaterial" )
            continue;
        if ( found < 0 || exports[ i ].objectName == name )
            found = (Int32) i;
    }
    if ( found < 0 )
    {
        report.AddWarning( SourceName, objectPath, "The package holds no physical material: the collider has the default material of the physics engine" );
        return -1;
    }
    CUnrealPhysicalMaterialReader reader;
    if ( !reader.Read( package, (UInt32) found, material ) )
    {
        report.AddWarning( SourceName, objectPath, "The physical material cannot be read: " + reader.GetError() );
        return -1;
    }
    for ( size_t n=0; n<reader.GetNotes().size(); ++n )
        report.AddInfo( SourceName, material.name, reader.GetNotes()[ n ] );
    for ( size_t i=0; i<scene.m_physicalMaterials.size(); ++i )
        if ( scene.m_physicalMaterials[ i ].name == material.name && scene.m_physicalMaterials[ i ].HasSameValues( material ) )
            return (Int32) i;
    scene.m_physicalMaterials.push_back( material );
    return (Int32) scene.m_physicalMaterials.size() - 1;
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
