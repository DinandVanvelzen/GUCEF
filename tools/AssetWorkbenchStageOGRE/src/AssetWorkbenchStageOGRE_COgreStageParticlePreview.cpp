/*
 *  AssetWorkbenchStageOGRE: plays the Ogre particle systems of what the workbench shows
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

#include <Ogre.h>
#include <OgreParticleSystem.h>
#include <OgreParticleEmitter.h>
#include <OgreParticleSystemManager.h>
#include <OgreScriptCompiler.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_CSTAGEEFFECTLINE_H
#include "AssetWorkbenchStageOGRE_CStageEffectLine.h"
#define ASSETWORKBENCHSTAGEOGRE_CSTAGEEFFECTLINE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_CSTAGEEFFECTLINE_H ? */

#include "AssetWorkbenchStageOGRE_COgreStageParticlePreview.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef TStageLineParticleStepping TStepping;

CORE::CString
FolderOf( const CORE::CString& fileName )
{
    const Int32 slash = fileName.HasChar( '/', false );
    return slash >= 0 ? fileName.SubstrFromRange( 0, (UInt32) slash ) : CORE::CString::Empty;
}

/** The names of the templates of a particle script: the words after "particle_system", without quotes */
void
GetTemplateNames( const CORE::CString& text, CORE::CString::StringVector& names )
{
    names.clear();
    const CORE::CString::StringVector lines = text.ParseElements( '\n', false );
    for ( size_t l=0; l<lines.size(); ++l )
    {
        const CORE::CString line = lines[ l ].Trim( true ).Trim( false );
        if ( !line.StartsWith( "particle_system " ) )
            continue;
        CORE::CString name = line.SubstrFromRange( 16, line.Length() ).Trim( true ).Trim( false );
        if ( name.Length() >= 2 && '"' == name[ 0 ] && '"' == name[ name.Length() - 1 ] )
            name = name.SubstrFromRange( 1, name.Length() - 1 );
        if ( !name.IsNULLOrEmpty() )
            names.push_back( name );
    }
}

/**
 *  Parses a particle script: templates are global in Ogre, so the templates of the same names that an earlier parse
 *  made (another mount of the same files, or the file before it was cooked again) are replaced
 */
bool
ParseParticleText( const CORE::CString& groupName, const CORE::CString& fileName, CORE::CString::StringVector& names )
{
    try
    {
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( fileName.STL_String(), groupName.STL_String() );
        const Ogre::String text = stream->getAsString();
        GetTemplateNames( CORE::CString( text ), names );
        Ogre::ParticleSystemManager& particles = Ogre::ParticleSystemManager::getSingleton();
        for ( size_t n=0; n<names.size(); ++n )
            if ( GUCEF_NULL != particles.getTemplate( names[ n ].STL_String() ) )
                particles.removeTemplate( names[ n ].STL_String() );
        Ogre::DataStreamPtr copy( OGRE_NEW Ogre::MemoryDataStream( fileName.STL_String(), (void*) text.c_str(), text.size(), false, true ) );
        Ogre::ScriptCompilerManager::getSingleton().parseScript( copy, groupName.STL_String() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageParticlePreview: The script " << fileName << " cannot be parsed: " << e.getDescription() );
        return false;
    }
    return true;
}

/** A name for a system the preview makes: unique in the scene managers */
CORE::CString
MakeSystemName( const CORE::CString& templateName )
{
    static UInt32 counter = 0;
    ++counter;
    return "Preview#" + CORE::UInt32ToString( counter ) + "#" + templateName;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageParticlePreview::COgreStageParticlePreview( void )
    : m_stage( GUCEF_NULL )
    , m_systems()
    , m_ownedNodes()
    , m_ownedSceneManager( GUCEF_NULL )
    , m_time( 0.0f )
    , m_playing( true )
    , m_observedRun( false )
    , m_hasObserved( false )
    , m_observed()
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    for ( UInt32 i=0; i<6; ++i )
        m_observed[ i ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

COgreStageParticlePreview::COgreStageParticlePreview( CIWorkbenchStage* stage )
    : m_stage( dynamic_cast< TStageLineWorkbenchStage* >( stage ) )
    , m_systems()
    , m_ownedNodes()
    , m_ownedSceneManager( GUCEF_NULL )
    , m_time( 0.0f )
    , m_playing( true )
    , m_observedRun( false )
    , m_hasObserved( false )
    , m_observed()
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    for ( UInt32 i=0; i<6; ++i )
        m_observed[ i ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

COgreStageParticlePreview::~COgreStageParticlePreview()
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    Clear();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageParticlePreview::ParseScriptsNear( const CORE::CString& groupName, const CORE::CString& fileName )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::ParticleSystemManager::getSingletonPtr() )
        return 0;
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    const CORE::CString folder = FolderOf( fileName );
    const CORE::CString prefix = folder.IsNULLOrEmpty() ? CORE::CString::Empty : folder + "/";
    Ogre::StringVectorPtr particleScripts;
    try
    {
        particleScripts = groups.findResourceNames( groupName.STL_String(), ( prefix + "*.particle" ).STL_String() );
        if ( !particleScripts || particleScripts->empty() )
            return 0;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageParticlePreview: The scripts next to " << fileName << " cannot be listed: " << e.getDescription() );
        return 0;
    }

    // the materials first: the templates name them
    CStageEffectLine::LoadMaterialScriptsNear( groupName, fileName );
    UInt32 parsed = 0;
    CORE::CString::StringVector names;
    for ( size_t i=0; i<particleScripts->size(); ++i )
        if ( ParseParticleText( groupName, (*particleScripts)[ i ], names ) )
            ++parsed;
    return parsed;
}

/*-------------------------------------------------------------------------*/

void
COgreStageParticlePreview::RemoveTemplatesOf( const CORE::CString& groupName )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::ParticleSystemManager::getSingletonPtr() )
        return;
    try
    {
        Ogre::ParticleSystemManager& particles = Ogre::ParticleSystemManager::getSingleton();
        Ogre::StringVectorPtr scripts = Ogre::ResourceGroupManager::getSingleton().findResourceNames( groupName.STL_String(), "*.particle" );
        for ( size_t i=0; scripts && i<scripts->size(); ++i )
        {
            CORE::CString::StringVector names;
            GetTemplateNames( CORE::CString( Ogre::ResourceGroupManager::getSingleton().openResource( (*scripts)[ i ], groupName.STL_String() )->getAsString() ), names );
            for ( size_t n=0; n<names.size(); ++n )
                if ( GUCEF_NULL != particles.getTemplate( names[ n ].STL_String() ) )
                    particles.removeTemplate( names[ n ].STL_String() );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageParticlePreview: The templates of the group " << groupName << " cannot be removed: " << e.getDescription() );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageParticlePreview::ParseMaterialsNear( const CORE::CString& groupName, const CORE::CString& fileName )
{GUCEF_TRACE;

    return CStageEffectLine::LoadMaterialScriptsNear( groupName, fileName );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageParticlePreview::ParseCookedMaterials( const CORE::CString& groupName, const CORE::CString& resourceRoot, const CORE::CString::StringVector& files )
{GUCEF_TRACE;

    return CStageEffectLine::LoadCookedMaterialScripts( groupName, resourceRoot, files );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageParticlePreview::ParseParticleScript( const CORE::CString& groupName, const CORE::CString& fileName, CORE::CString::StringVector& templates )
{GUCEF_TRACE;

    templates.clear();
    if ( GUCEF_NULL == Ogre::ParticleSystemManager::getSingletonPtr() )
        return false;

    // the materials next to the script first; this script is parsed with the others there (or alone)
    if ( 0 == ParseScriptsNear( groupName, fileName ) )
    {
        CORE::CString::StringVector ignored;
        if ( !ParseParticleText( groupName, fileName, ignored ) )
            return false;
    }
    CORE::CString text;
    try
    {
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( fileName.STL_String(), groupName.STL_String() );
        text = stream->getAsString();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageParticlePreview: The script " << fileName << " cannot be read: " << e.getDescription() );
        return false;
    }
    CORE::CString::StringVector names;
    GetTemplateNames( text, names );
    for ( size_t n=0; n<names.size(); ++n )
        if ( GUCEF_NULL != Ogre::ParticleSystemManager::getSingleton().getTemplate( names[ n ].STL_String() ) )
            templates.push_back( names[ n ] );
    return !templates.empty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageParticlePreview::CollectBelow( Ogre::SceneNode* node )
{GUCEF_TRACE;

    for ( size_t i=0; i<node->numAttachedObjects(); ++i )
    {
        Ogre::MovableObject* object = node->getAttachedObject( i );
        if ( "ParticleSystem" != object->getMovableType() )
            continue;
        SSystem entry;
        entry.system = static_cast< Ogre::ParticleSystem* >( object );
        entry.prewarm = TStepping::GetPrewarm( node );
        entry.owned = false;
        // the time line drives the system, not Ogre's frame time
        TStepping::TakeOver( *entry.system );
        m_systems.push_back( entry );
    }
    CStageEffectLine::TSceneNodeVector children;
    CStageEffectLine::GetChildren( *node, children );
    for ( size_t c=0; c<children.size(); ++c )
        CollectBelow( children[ c ] );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageParticlePreview::ReadParticleScript( const CORE::CString& groupName, const CORE::CString& fileName, CORE::CString::StringVector& templates )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    return ParseParticleScript( groupName, fileName, templates );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageParticlePreview::CollectFromScene( CIStageScene& scene )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    Clear();
    TStageLineScene* ogreScene = dynamic_cast< TStageLineScene* >( &scene );
    Ogre::SceneNode* root = GUCEF_NULL != ogreScene ? ogreScene->GetRoot() : GUCEF_NULL;
    if ( GUCEF_NULL == root )
        return 0;
    CollectBelow( root );
    if ( !m_systems.empty() )
        Restart();
    return (UInt32) m_systems.size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageParticlePreview::CreateFromTemplates( const CORE::CString::StringVector& templates )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    Clear();
    Ogre::SceneManager* sceneManager = GUCEF_NULL != m_stage ? m_stage->GetSceneManager() : GUCEF_NULL;
    Ogre::SceneNode* parent = GUCEF_NULL != m_stage ? m_stage->GetContentNode() : GUCEF_NULL;
    if ( GUCEF_NULL == sceneManager || GUCEF_NULL == parent )
        return 0;
    m_ownedSceneManager = sceneManager;
    const Float32 spacing = 2.0f;
    const Float32 start = -0.5f * spacing * (Float32) ( templates.size() > 0 ? templates.size() - 1 : 0 );
    for ( size_t t=0; t<templates.size(); ++t )
    {
        try
        {
            Ogre::ParticleSystem* system = CStageEffectLine::CreateParticleSystem( *sceneManager, MakeSystemName( templates[ t ] ), templates[ t ] );
            Ogre::SceneNode* node = CStageEffectLine::CreateNode( *parent, Ogre::Vector3( start + spacing * (Float32) t, 0.0f, 0.0f ) );
            node->attachObject( system );
            TStepping::TakeOver( *system );
            SSystem entry;
            entry.system = system;
            entry.prewarm = 0.0f;
            entry.owned = true;
            m_systems.push_back( entry );
            m_ownedNodes.push_back( node );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageParticlePreview: The template " << templates[ t ] << " cannot be made: " << e.getDescription() );
        }
    }
    if ( !m_systems.empty() )
        Restart();
    return (UInt32) m_systems.size();
}

/*-------------------------------------------------------------------------*/

void
COgreStageParticlePreview::Clear( void )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    for ( size_t s=0; s<m_systems.size(); ++s )
    {
        if ( !m_systems[ s ].owned || GUCEF_NULL == m_ownedSceneManager )
            continue;
        Ogre::ParticleSystem* system = m_systems[ s ].system;
        if ( GUCEF_NULL != system->getParentSceneNode() )
            system->getParentSceneNode()->detachObject( system );
        m_ownedSceneManager->destroyParticleSystem( system );
    }
    for ( size_t n=0; n<m_ownedNodes.size(); ++n )
        if ( GUCEF_NULL != m_ownedSceneManager )
            m_ownedSceneManager->destroySceneNode( m_ownedNodes[ n ] );
    m_systems.clear();
    m_ownedNodes.clear();
    m_ownedSceneManager = GUCEF_NULL;
    m_time = 0.0f;
    m_hasObserved = false;
    m_observedRun = false;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageParticlePreview::GetSystemCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_systems.size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageParticlePreview::GetParticleCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t s=0; s<m_systems.size(); ++s )
        count += (UInt32) m_systems[ s ].system->getNumParticles();
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageParticlePreview::GetLengthInMs( void ) const
{GUCEF_TRACE;

    // at least a second (GetLength() gives at least that per system)
    Float32 longest = 1.0f;
    for ( size_t s=0; s<m_systems.size(); ++s )
    {
        const Float32 length = TStepping::GetLength( *m_systems[ s ].system );
        longest = length > longest ? length : longest;
    }
    return (UInt32) ( longest * 1000.0f + 0.5f );
}

/*-------------------------------------------------------------------------*/

void
COgreStageParticlePreview::SetPlaying( bool playing )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    m_playing = playing;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageParticlePreview::IsPlaying( void ) const
{GUCEF_TRACE;

    return m_playing;
}

/*-------------------------------------------------------------------------*/

void
COgreStageParticlePreview::Advance( Float32 seconds )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    if ( seconds <= 0.0f || m_systems.empty() )
        return;
    for ( size_t s=0; s<m_systems.size(); ++s )
        TStepping::Advance( *m_systems[ s ].system, m_systems[ s ].stepping, seconds );
    m_time += seconds;
    Observe();
}

/*-------------------------------------------------------------------------*/

void
COgreStageParticlePreview::Restart( void )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    // seeded per system by its place, so every restart replays the same particles
    for ( size_t s=0; s<m_systems.size(); ++s )
        TStepping::Restart( *m_systems[ s ].system, m_systems[ s ].stepping, (UInt32) s, m_systems[ s ].prewarm );
    m_time = 0.0f;
    Observe();
}

/*-------------------------------------------------------------------------*/

void
COgreStageParticlePreview::SetTime( Float32 seconds )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    Restart();
    Advance( seconds );
}

/*-------------------------------------------------------------------------*/

Float32
COgreStageParticlePreview::GetTime( void ) const
{GUCEF_TRACE;

    return m_time;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageParticlePreview::GetBoundingSphere( COrbitController::SVector3& center, Float32& radius ) const
{GUCEF_TRACE;

    Ogre::AxisAlignedBox box;
    for ( size_t s=0; s<m_systems.size(); ++s )
    {
        Ogre::AxisAlignedBox systemBox;
        if ( CStageEffectLine::GetWorldBox( *m_systems[ s ].system, systemBox ) )
            box.merge( systemBox );
    }
    if ( !box.isFinite() || box.isNull() )
        return false;
    const Ogre::Vector3 middle = box.getCenter();
    center = COrbitController::SVector3( middle.x, middle.y, middle.z );
    radius = 0.5f * box.getSize().length();
    if ( radius < 1e-3f )
        radius = 1.0f;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreStageParticlePreview::Observe( void ) const
{GUCEF_TRACE;

    // what the particles reach now, added to what they reached before
    for ( size_t s=0; s<m_systems.size(); ++s )
    {
        Ogre::AxisAlignedBox systemBox;
        if ( 0 == m_systems[ s ].system->getNumParticles() || !CStageEffectLine::GetWorldBox( *m_systems[ s ].system, systemBox ) )
            continue;
        const Ogre::Vector3 low = systemBox.getMinimum(), high = systemBox.getMaximum();
        const Float32 values[ 6 ] = { low.x, low.y, low.z, high.x, high.y, high.z };
        for ( UInt32 i=0; i<6; ++i )
        {
            if ( !m_hasObserved )
                m_observed[ i ] = values[ i ];
            else
                m_observed[ i ] = i < 3 ? ( values[ i ] < m_observed[ i ] ? values[ i ] : m_observed[ i ] ) : ( values[ i ] > m_observed[ i ] ? values[ i ] : m_observed[ i ] );
        }
        m_hasObserved = true;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreStageParticlePreview::HasObservedRun( void ) const
{GUCEF_TRACE;

    return m_observedRun;
}

/*-------------------------------------------------------------------------*/

void
COgreStageParticlePreview::ObserveRun( Float32 seconds )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    if ( m_systems.empty() || seconds <= 0.0f )
        return;
    const Float32 before = m_time;
    for ( Float32 at = 0.25f; at <= seconds + 1e-4f; at += 0.25f )
        SetTime( at );
    SetTime( before );
    m_observedRun = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageParticlePreview::GetBoundingBox( COrbitController::SVector3& minimum, COrbitController::SVector3& maximum, Float32 minimumSize ) const
{GUCEF_TRACE;

    Observe();

    Float32 low[ 3 ], high[ 3 ];
    if ( m_hasObserved )
    {
        for ( UInt32 i=0; i<3; ++i )
        {
            low[ i ] = m_observed[ i ];
            high[ i ] = m_observed[ 3 + i ];
        }
    }
    else
    {
        // nothing has run: where the systems start is the middle of the frame
        if ( m_systems.empty() )
            return false;
        Ogre::AxisAlignedBox starts;
        for ( size_t s=0; s<m_systems.size(); ++s )
            if ( GUCEF_NULL != m_systems[ s ].system->getParentNode() )
                starts.merge( CStageEffectLine::GetWorldPosition( *m_systems[ s ].system->getParentNode() ) );
        if ( starts.isNull() )
            return false;
        for ( UInt32 i=0; i<3; ++i )
        {
            low[ i ] = starts.getMinimum()[ i ];
            high[ i ] = starts.getMaximum()[ i ];
        }
    }

    // a box that has nothing to frame on its biggest side
    Float32 biggest = 0.0f;
    for ( UInt32 i=0; i<3; ++i )
        if ( high[ i ] - low[ i ] > biggest )
            biggest = high[ i ] - low[ i ];
    if ( biggest < minimumSize )
    {
        for ( UInt32 i=0; i<3; ++i )
        {
            const Float32 middle = 0.5f * ( low[ i ] + high[ i ] );
            low[ i ] = middle - 0.5f * minimumSize;
            high[ i ] = middle + 0.5f * minimumSize;
        }
    }
    minimum = COrbitController::SVector3( low[ 0 ], low[ 1 ], low[ 2 ] );
    maximum = COrbitController::SVector3( high[ 0 ], high[ 1 ], high[ 2 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreStageParticlePreview::WriteInspectorData( CORE::CDataNode& root ) const
{GUCEF_TRACE;

    if ( m_systems.empty() )
        return;
    CORE::CDataNode* particles = root.AddChild( "Particles" );
    particles->SetAttribute( "Systems", CORE::UInt32ToString( (UInt32) m_systems.size() ) );
    particles->SetAttribute( "Particles", CORE::UInt32ToString( GetParticleCount() ) );
    particles->SetAttribute( "Time", CORE::ToString( m_time ) + " s" );
    particles->SetAttribute( "Playing", m_playing ? "true" : "false" );
    for ( size_t s=0; s<m_systems.size(); ++s )
    {
        const Ogre::ParticleSystem* system = m_systems[ s ].system;
        CORE::CDataNode* entry = particles->AddChild( "System" + CORE::UInt32ToString( (UInt32) s ) );
        entry->SetAttribute( "Name", CORE::CString( system->getName() ) );
        entry->SetAttribute( "Script", CORE::CString( system->getOrigin() ) );
        entry->SetAttribute( "Particles", CORE::UInt32ToString( (UInt32) system->getNumParticles() ) + " of " + CORE::UInt32ToString( (UInt32) system->getParticleQuota() ) );
        entry->SetAttribute( "Emitters", CORE::UInt32ToString( (UInt32) system->getNumEmitters() ) );
        entry->SetAttribute( "Affectors", CORE::UInt32ToString( (UInt32) system->getNumAffectors() ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
