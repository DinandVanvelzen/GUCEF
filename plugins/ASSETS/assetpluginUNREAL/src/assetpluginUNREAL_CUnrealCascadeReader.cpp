/*
 *  assetpluginUNREAL: Reads a ParticleSystem (Cascade) export of an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H
#include "assetpluginUNREAL_CUnrealCascadeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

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

CUnrealCascadeReader::CUnrealCascadeReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealCascadeReader::Read( CUnrealPackage& package, UInt32 systemExport, CUnrealCascade& out )
{GUCEF_TRACE;

    out = CUnrealCascade();
    m_notes.clear();
    m_error.Clear();

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( systemExport >= exports.size() )
    {
        m_error = "The export " + CORE::UInt32ToString( systemExport ) + " is not an export of the package";
        return false;
    }
    const CORE::CString className = package.GetClassName( exports[ systemExport ] );
    if ( className != "ParticleSystem" )
    {
        m_error = "The export " + CORE::UInt32ToString( systemExport ) + " is of the class " + className + ", not a ParticleSystem";
        return false;
    }

    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* root = cache.Get( package, (Int32) systemExport );
    if ( GUCEF_NULL == root )
    {
        m_error = "The properties of the particle system cannot be read: " + cache.GetError();
        return false;
    }
    const CUnrealObjectProperties system( *root );

    out.name = exports[ systemExport ].objectName;
    out.warmupTime = system.GetDouble( "WarmupTime" );
    out.updateFps = system.GetDouble( "UpdateTime_FPS" );
    out.delay = system.GetDouble( "Delay" );
    if ( system.GetBool( "bUseDelayRange" ) )
        m_notes.push_back( "The start delay of the system is a range of " + CORE::DoubleToString( system.GetDouble( "DelayLow" ) ) + " to " + CORE::DoubleToString( out.delay ) + " seconds; the upper value is kept" );
    if ( system.GetBool( "bUseFixedRelativeBoundingBox" ) )
    {
        out.hasFixedBounds = true;
        static const char* const axes[] = { "x", "y", "z" };
        for ( UInt32 c=0; c<3; ++c )
        {
            out.fixedBoundsMin[ c ] = system.GetComponent( "FixedRelativeBoundingBox/min", axes[ c ] );
            out.fixedBoundsMax[ c ] = system.GetComponent( "FixedRelativeBoundingBox/max", axes[ c ] );
        }
    }

    const UInt32 emitterCount = system.GetCount( "Emitters" );
    for ( UInt32 e=0; e<emitterCount; ++e )
    {
        const Int32 reference = system.GetInt32( "Emitters/" + CORE::UInt32ToString( e ) );
        if ( reference <= 0 )
        {
            m_notes.push_back( "Emitter " + CORE::UInt32ToString( e ) + " of the particle system is empty or refers to another package; skipped" );
            continue;
        }
        CUnrealCascade::SEmitter emitter;
        if ( ReadEmitter( package, cache, reference - 1, e, emitter ) )
            out.emitters.push_back( emitter );
    }
    return true;
}


bool
CUnrealCascadeReader::ReadEmitter( CUnrealPackage& package, CUnrealExportPropertyCache& cache, Int32 emitterExport, UInt32 position, CUnrealCascade::SEmitter& emitter )
{GUCEF_TRACE;

    const CORE::CDataNode* emitterRoot = cache.Get( package, emitterExport );
    if ( GUCEF_NULL == emitterRoot )
    {
        m_notes.push_back( "Emitter " + CORE::UInt32ToString( position ) + " of the particle system cannot be read: " + cache.GetError() );
        return false;
    }
    const CUnrealObjectProperties properties( *emitterRoot );
    const CUnrealPackage::TExportVector& exports = package.GetExports();

    emitter.exportIndex = emitterExport;
    emitter.name = properties.GetString( "EmitterName" );
    if ( emitter.name.IsNULLOrEmpty() )
        emitter.name = exports[ (size_t) emitterExport ].objectName;

    // the level 0 is the one that converts; the array holds the levels in order, the property Level says which one a level is
    const UInt32 levelCount = properties.GetCount( "LODLevels" );
    Int32 levelExport = -1;
    const CORE::CDataNode* levelRoot = GUCEF_NULL;
    for ( UInt32 l=0; l<levelCount && GUCEF_NULL == levelRoot; ++l )
    {
        const Int32 reference = properties.GetInt32( "LODLevels/" + CORE::UInt32ToString( l ) );
        if ( reference <= 0 )
            continue;
        const CORE::CDataNode* candidate = cache.Get( package, reference - 1 );
        if ( GUCEF_NULL != candidate && 0 == CUnrealObjectProperties( *candidate ).GetInt32( "Level", 0 ) )
        {
            levelExport = reference - 1;
            levelRoot = candidate;
        }
    }
    if ( GUCEF_NULL == levelRoot )
    {
        m_notes.push_back( "Emitter '" + emitter.name + "' has no level of detail 0; it has no modules" );
        emitter.enabled = false;
        return true;
    }
    const CUnrealObjectProperties level( *levelRoot );
    if ( levelCount > 1 )
        m_notes.push_back( "Emitter '" + emitter.name + "' has " + CORE::UInt32ToString( levelCount ) + " levels of detail; level 0 is read" );
    if ( !level.GetBool( "bEnabled", true ) )
    {
        emitter.enabled = false;
        m_notes.push_back( "Level of detail 0 of emitter '" + emitter.name + "' is disabled" );
    }

    const Int32 required = level.GetInt32( "RequiredModule", 0 );
    if ( required > 0 )
        emitter.requiredExport = required - 1;
    const Int32 spawn = level.GetInt32( "SpawnModule", 0 );
    if ( spawn > 0 )
        emitter.spawnExport = spawn - 1;
    const Int32 typeData = level.GetInt32( "TypeDataModule", 0 );
    if ( typeData > 0 && (size_t) ( typeData - 1 ) < exports.size() )
    {
        emitter.typeDataExport = typeData - 1;
        emitter.typeDataClass = package.GetClassName( exports[ (size_t) emitter.typeDataExport ] );
    }

    const UInt32 moduleCount = level.GetCount( "Modules" );
    for ( UInt32 m=0; m<moduleCount; ++m )
    {
        const Int32 reference = level.GetInt32( "Modules/" + CORE::UInt32ToString( m ) );
        if ( reference <= 0 )
            continue;
        const Int32 moduleExport = reference - 1;
        if ( (size_t) moduleExport >= exports.size() )
            continue;
        if ( moduleExport == emitter.requiredExport || moduleExport == emitter.spawnExport || moduleExport == emitter.typeDataExport )
            continue;

        CUnrealCascade::SModule module;
        module.exportIndex = moduleExport;
        module.className = package.GetClassName( exports[ (size_t) moduleExport ] );

        // the flags are the ones written in the package; a flag that is not written has the value of the class default, which is not known here and is false
        const CORE::CDataNode* moduleRoot = cache.Get( package, moduleExport );
        if ( GUCEF_NULL != moduleRoot )
        {
            const CUnrealObjectProperties flags( *moduleRoot );
            module.enabled = flags.GetBool( "bEnabled", true );
            module.spawn = flags.GetBool( "bSpawnModule", false );
            module.update = flags.GetBool( "bUpdateModule", false );
        }
        else
            m_notes.push_back( "The module " + module.className + " of emitter '" + emitter.name + "' cannot be read: " + cache.GetError() );
        emitter.modules.push_back( module );
    }
    return true;
}


const CORE::CString&
CUnrealCascadeReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealCascadeReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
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
