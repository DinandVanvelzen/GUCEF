/*
 *  AssetWorkbenchLib: the animation of the model in the 3D view, through gucefANIMATION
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

#include <math.h>

#include <Ogre.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#include "animpluginOGRE_COgreSkeletonImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#include "animpluginOGRE_COgreClipImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#ifndef ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#include "AssetConverterLib_CRigMappingLookup.h"
#define ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#endif /* ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H ? */

#include "AssetWorkbenchLib_CModelAnimator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CModelAnimator::GraphFolder = "gucefANIMATION/animgraphs";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

template < class T >
CORE::CTSharedPtr< const T, MT::CMutex >
Share( T* object )
{
    // filled through a pointer to the mutable object, shared as immutable
    CORE::CTSharedPtr< T, MT::CMutex > owned( object );
    return CORE::CTSharedPtr< const T, MT::CMutex >( owned );
}

typedef MATH::TFloat32Quaternion TQuaternion;
typedef MATH::TFloat32Vector3D TVector;

/** How many events the log of the panel keeps */
const UInt32 EventLogSize = 8;

/** The longest step a playing graph is updated by: a longer gap is a jump, evaluated from the start */
const Float64 LongestStep = 0.25;

const char* const SourceKindPrefixes[ CModelAnimator::SOURCEKIND_COUNT ] = { "", "Procedural: ", "Graph: ", "Placeholder: ", "Library: ", "Authoring: " };

CORE::CString
Quote( const CORE::CString& text )
{
    CORE::CString quoted = "\"";
    const char* c = text.C_String();
    for ( UInt32 i=0; i<text.ByteSize()-1; ++i )
    {
        if ( '"' == c[ i ] || '\\' == c[ i ] )
            quoted += '\\';
        quoted += c[ i ];
    }
    return quoted + "\"";
}

CORE::CString
QuoteList( const CORE::CString::StringVector& names )
{
    CORE::CString list = "[";
    for ( size_t i=0; i<names.size(); ++i )
        list += ( 0 == i ? CORE::CString::Empty : CORE::CString( ", " ) ) + Quote( names[ i ] );
    return list + "]";
}

CORE::CString
Number( Float32 value )
{
    return CORE::FloatToString( value );
}

bool
ParseJson( const CORE::CString& text, CORE::CDataNode& tree, CORE::CString& problem )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) || codec.IsNULL() )
    {
        problem = "no JSON codec is loaded";
        return false;
    }
    tree.Clear();
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( text.ByteSize() - 1, text.C_String() );
    CORE::CDynamicBufferAccess access( buffer );
    if ( !codec->BuildDataTree( &tree, &access ) )
    {
        problem = "the JSON cannot be read";
        return false;
    }
    return true;
}

/** The bones of the first of the roles the mapping maps, as "profile.Role" */
bool
FindRoleBones( const ANIMATION::CRigMapping& mapping, const char* const* roles, UInt32 count, CORE::CString::StringVector& bones )
{
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString role = roles[ i ];
        const Int32 dot = role.HasChar( '.', true );
        bones.clear();
        if ( dot > 0 && mapping.GetBonesOfRole( role.SubstrFromRange( 0, (UInt32) dot ), role.SubstrFromRange( (UInt32) dot + 1, role.Length() ), bones ) && !bones.empty() )
            return true;
    }
    bones.clear();
    return false;
}

/** The longest run of bones that each have one child, from a bone with one child down: a tail, a tentacle, a neck */
void
FindLongestChain( const ANIMATION::CSkeletonDefinition& skeleton, CORE::CString::StringVector& chain )
{
    const UInt32 count = skeleton.GetBoneCount();
    GUCEF::vector< UInt32 > children( count, 0 );
    GUCEF::vector< Int32 > onlyChild( count, -1 );
    for ( UInt32 b=0; b<count; ++b )
    {
        const Int32 parent = skeleton.GetBone( b ).parent;
        if ( parent >= 0 )
        {
            ++children[ parent ];
            onlyChild[ parent ] = (Int32) b;
        }
    }
    chain.clear();
    for ( UInt32 b=0; b<count; ++b )
    {
        const Int32 parent = skeleton.GetBone( b ).parent;
        // a chain starts where its parent branches (or at a root)
        if ( parent >= 0 && 1 == children[ parent ] )
            continue;
        CORE::CString::StringVector run;
        Int32 bone = (Int32) b;
        while ( bone >= 0 )
        {
            run.push_back( skeleton.GetBone( (UInt32) bone ).name );
            bone = 1 == children[ bone ] ? onlyChild[ bone ] : -1;
        }
        if ( run.size() > chain.size() )
            chain = run;
    }
    if ( chain.size() < 4 )
        chain.clear();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CModelAnimator::SSource::SSource( void )
    : name()
    , description()
    , kind( SOURCEKIND_MODEL_CLIP )
    , lengthInMs( 0 )
    , loops( true )
    , clip()
    , graph()
    , origin()
    , companions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CModelAnimator::CModelAnimator( void )
    : m_entity( GUCEF_NULL )
    , m_skeleton()
    , m_proposal()
    , m_mapping()
    , m_bindings( GUCEF_NULL )
    , m_animated()
    , m_sources()
    , m_libraryClips()
    , m_selected( -1 )
    , m_player()
    , m_graph()
    , m_parameters()
    , m_pose()
    , m_rootMotionMode( ANIMATION::ROOTMOTIONMODE_IN_PLACE )
    , m_rootMotion()
    , m_time( 0.0 )
    , m_hasTime( false )
    , m_layerClip()
    , m_layerClipPaths()
    , m_eventLog()
    , m_authored()
    , m_hasAuthored( false )
    , m_attachSerial( 0 )
    , m_companionPlayers()
    , m_companionBones()
    , m_companionPose()
    , m_fxPlayer( GUCEF_NULL )
    , m_sockets()
    , m_fx()
    , m_fxTarget( 0 )
    , m_socketSet()
    , m_clipEvents()
    , m_socketsOnBones( false )
{GUCEF_TRACE;

    ANIMATION::CSocketSet::CreateHumanoidDefaults( m_socketSet );
}

/*-------------------------------------------------------------------------*/

CModelAnimator::~CModelAnimator()
{GUCEF_TRACE;

    Detach();
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::Attach( Ogre::Entity* entity, CORE::CString& problem )
{GUCEF_TRACE;

    Detach();
    if ( GUCEF_NULL == entity || !entity->hasSkeleton() || !entity->getMesh() || !entity->getMesh()->getSkeleton() )
    {
        problem = "the model has no skeleton";
        return false;
    }
    const Ogre::SkeletonPtr ogreSkeleton = entity->getMesh()->getSkeleton();
    ANIMATION::CSkeletonDefinition* definition = GUCEF_NEW ANIMATION::CSkeletonDefinition();
    if ( !ANIMPLUGINOGRE::COgreSkeletonImporter::Import( *ogreSkeleton, *definition, GUCEF_NULL, &problem ) )
    {
        GUCEF_DELETE definition;
        problem = "the skeleton cannot be imported: " + problem;
        return false;
    }
    m_entity = entity;
    m_skeleton = Share( definition );
    ++m_attachSerial;
    m_pose.Reserve( definition->GetBoneCount() );
    m_companionPose.Reserve( definition->GetBoneCount() );

    ANIMATION::CRigProfileRegistry& profiles = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    m_bindings = GUCEF_NEW ANIMATION::CAnimationBindingCache( profiles );
    m_proposal.Clear();
    if ( ASSETCONVERTER::CRigMappingLookup::Propose( *definition, profiles, m_proposal ) && !m_proposal.mapping.bindings.empty() )
    {
        ANIMATION::CRigMapping* mapping = GUCEF_NEW ANIMATION::CRigMapping( m_proposal.mapping );
        mapping->SetSkeleton( *definition );
        m_mapping = Share( mapping );
    }
    VFS::CVfsGlobal::Instance()->GetVfs().MountModuleData( "gucefANIMATION" );
    ListSources();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CModelAnimator: " << definition->GetBoneCount() << " bones, mapping " << DescribeMapping() << ", "
        << (UInt32) m_sources.size() << " animation sources" );
    BindEffects();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::Detach( void )
{GUCEF_TRACE;

    // the target goes from the player before the sockets and the bones it reads
    UnbindEffects();
    Unbind();
    if ( m_animated.IsBound() )
        m_animated.Unbind( true );
    m_selected = -1;
    m_sources.clear();
    m_libraryClips.clear();
    m_assetClips.clear();
    m_authored = SSource();
    m_hasAuthored = false;
    m_mapping = ANIMATION::TRigMappingPtr();
    m_proposal.Clear();
    GUCEF_DELETE m_bindings;
    m_bindings = GUCEF_NULL;
    m_skeleton = ANIMATION::TSkeletonDefinitionPtr();
    m_entity = GUCEF_NULL;
    m_layerClip.Clear();
    m_eventLog.clear();
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::IsAttached( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity;
}

/*-------------------------------------------------------------------------*/

UInt32
CModelAnimator::GetAttachSerial( void ) const
{GUCEF_TRACE;

    return m_attachSerial;
}

/*-------------------------------------------------------------------------*/

const ANIMATION::TSkeletonDefinitionPtr&
CModelAnimator::GetSkeleton( void ) const
{GUCEF_TRACE;

    return m_skeleton;
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CRigMappingProposal&
CModelAnimator::GetProposal( void ) const
{GUCEF_TRACE;

    return m_proposal;
}

/*-------------------------------------------------------------------------*/

const ANIMATION::TRigMappingPtr&
CModelAnimator::GetMapping( void ) const
{GUCEF_TRACE;

    return m_mapping;
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::SetMapping( const ANIMATION::CRigMapping& mapping, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_skeleton.IsNULL() )
    {
        problem = "no model with a skeleton is shown";
        return false;
    }
    ANIMATION::CRigMapping::TStringVector problems;
    ANIMATION::CRigProfileRegistry& profiles = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    if ( !mapping.ValidateAgainst( profiles, *m_skeleton, &problems ) )
    {
        problem = "the mapping does not fit the skeleton";
        for ( size_t i=0; i<problems.size() && i<4; ++i )
            problem += ( 0 == i ? CORE::CString( ": " ) : CORE::CString( "; " ) ) + problems[ i ];
        return false;
    }
    ANIMATION::CRigMapping* copy = GUCEF_NEW ANIMATION::CRigMapping( mapping );
    // the corrections of the reference pose follow the roles; a mapping read from a file keeps its own
    if ( copy->referenceCorrections.empty() )
        ANIMATION::CReferencePoseSolver().Solve( *m_skeleton, profiles, *copy );
    copy->SetSkeleton( *m_skeleton );

    // what plays is bound again with the new mapping, by name
    const CORE::CString selected = m_selected >= 0 && m_selected < (Int32) m_sources.size() ? m_sources[ m_selected ].name : CORE::CString::Empty;
    Unbind();
    m_selected = -1;
    m_bindings->Clear();
    m_mapping = Share( copy );
    ListSources();
    if ( !selected.IsNULLOrEmpty() )
    {
        CORE::CString ignored;
        const Int32 index = FindSource( selected );
        if ( index >= 0 )
            Select( index, ignored );
    }
    // the role sockets resolve through the new mapping
    BindEffects();
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CModelAnimator::DescribeMapping( void ) const
{GUCEF_TRACE;

    if ( m_mapping.IsNULL() || m_mapping->bindings.empty() )
        return "none";
    CORE::CString text;
    for ( size_t b=0; b<m_mapping->bindings.size(); ++b )
    {
        const ANIMATION::CRigMapping::SBinding& binding = m_mapping->bindings[ b ];
        text += ( 0 == b ? CORE::CString::Empty : CORE::CString( " + " ) ) + binding.profileId + " (";
        if ( binding.partial )
            text += "partial, ";
        text += CORE::UInt32ToString( (UInt32) binding.roles.size() ) + " roles";
        ANIMATION::CRigMapping::TChainMap::const_iterator c = binding.chains.begin();
        while ( c != binding.chains.end() )
        {
            text += ", " + (*c).first + ": " + CORE::UInt32ToString( (UInt32) (*c).second.size() ) + " bones";
            ++c;
        }
        if ( !binding.attach.IsNULLOrEmpty() )
            text += ", below " + binding.attach;
        text += ")";
    }
    return text;
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::ListSources( void )
{GUCEF_TRACE;

    m_sources.clear();
    if ( GUCEF_NULL == m_entity || m_skeleton.IsNULL() )
        return;

    // the animations of the model itself, as clips of its skeleton
    const Ogre::SkeletonPtr ogreSkeleton = m_entity->getMesh()->getSkeleton();
    for ( unsigned short a=0; a<ogreSkeleton->getNumAnimations(); ++a )
    {
        const Ogre::Animation* animation = ogreSkeleton->getAnimation( a );
        ANIMATION::CAnimationClip* clip = GUCEF_NEW ANIMATION::CAnimationClip();
        CORE::CString problem;
        if ( !ANIMPLUGINOGRE::COgreClipImporter::Import( *animation, *ogreSkeleton, *clip, m_skeleton.GetPointerAlways(), GUCEF_NULL, 0.0f, &problem ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelAnimator: The animation " << animation->getName() << " cannot be played: " << problem );
            GUCEF_DELETE clip;
            continue;
        }
        SSource source;
        source.name = animation->getName();
        source.kind = SOURCEKIND_MODEL_CLIP;
        source.description = "an animation of the model, played through gucefANIMATION";
        source.lengthInMs = (UInt32) ( clip->GetInfo().duration * 1000.0f + 0.5f );
        source.loops = true;
        source.clip = Share( clip );
        m_sources.push_back( source );
    }

    // the authored clips of the asset: clips of the model, in place of a cooked animation of the same name
    const size_t cooked = m_sources.size();
    for ( size_t a=0; a<m_assetClips.size(); ++a )
    {
        SSource source = m_assetClips[ a ];
        if ( source.clip.IsNULL() )
            continue;
        const ANIMATION::CAnimationClipInfo& info = source.clip->GetInfo();
        const CORE::CString wanted = info.name.IsNULLOrEmpty() ? CORE::CString( "clip" ) : info.name;
        source.kind = SOURCEKIND_MODEL_CLIP;
        source.name = wanted;
        source.lengthInMs = (UInt32) ( info.duration * 1000.0f + 0.5f );
        source.loops = info.loop;
        size_t place = m_sources.size();
        for ( size_t i=0; i<cooked && place == m_sources.size(); ++i )
            if ( m_sources[ i ].name == wanted && m_sources[ i ].origin.IsNULLOrEmpty() )
                place = i;
        if ( place < m_sources.size() )
        {
            m_sources[ place ] = source;
            continue;
        }
        UInt32 n = 2;
        for ( size_t i=0; i<m_sources.size(); ++i )
        {
            if ( m_sources[ i ].name != source.name )
                continue;
            source.name = wanted + " " + CORE::UInt32ToString( n++ );
            i = (size_t) -1;
        }
        m_sources.push_back( source );
    }

    AddProceduralSources();
    AddGraphFileSources();

    // the humanoid placeholders, when there is a humanoid to play them on
    if ( !m_mapping.IsNULL() && GUCEF_NULL != m_mapping->FindBinding( "humanoid" ) )
    {
        for ( UInt32 m=0; m<ANIMATION::CHumanoidPlaceholderClips::GetMotionCount(); ++m )
        {
            SSource source;
            source.clip = ANIMATION::CHumanoidPlaceholderClips::Create( m );
            if ( source.clip.IsNULL() )
                continue;
            source.kind = SOURCEKIND_PLACEHOLDER;
            source.name = CORE::CString( SourceKindPrefixes[ SOURCEKIND_PLACEHOLDER ] ) + ANIMATION::CHumanoidPlaceholderClips::GetMotionName( m );
            source.description = CORE::CString( "placeholder humanoid clip made in code: " ) + ANIMATION::CHumanoidPlaceholderClips::GetMotionDescription( m );
            source.lengthInMs = (UInt32) ( source.clip->GetInfo().duration * 1000.0f + 0.5f );
            source.loops = source.clip->GetInfo().loop;
            source.origin = ANIMATION::CHumanoidPlaceholderClips::GetLibraryPath( m );
            m_sources.push_back( source );
        }
    }
    m_sources.insert( m_sources.end(), m_libraryClips.begin(), m_libraryClips.end() );
    if ( m_hasAuthored )
        m_sources.push_back( m_authored );
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::AddGraphSource( ESourceKind kind, const CORE::CString& name, const CORE::CString& description, const CORE::CString& json, const CORE::CString& origin )
{GUCEF_TRACE;

    CORE::CDataNode tree;
    CORE::CString problem;
    ANIMATION::CAnimationGraphDefinition* graph = GUCEF_NEW ANIMATION::CAnimationGraphDefinition();
    if ( !ParseJson( json, tree, problem ) || !graph->Read( tree, problem ) || !FillMissingClips( *graph ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelAnimator: The graph " << name << " cannot be made: " << problem );
        GUCEF_DELETE graph;
        return false;
    }
    SSource source;
    source.kind = kind;
    source.name = CORE::CString( SourceKindPrefixes[ kind ] ) + name;
    source.description = description;
    source.lengthInMs = GraphTimelineLengthInMs;
    source.loops = true;
    source.graph = Share( graph );
    source.origin = origin;
    m_sources.push_back( source );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::AddProceduralSources( void )
{GUCEF_TRACE;

    const ANIMATION::CRigMapping* mapping = m_mapping.GetPointerAlways();
    const CORE::CString header = "{ \"format\": \"animgraph\", \"version\": 1, ";

    // a body or a tail: slither when it moves, sway when it stands
    CORE::CString::StringVector chain;
    const char* const chainRoles[] = { "serpent.Body", "quadruped.Tail", "bird.Tail" };
    if ( GUCEF_NULL == mapping || !FindRoleBones( *mapping, chainRoles, 3, chain ) )
        FindLongestChain( *m_skeleton, chain );
    if ( !chain.empty() )
    {
        const CORE::CString bones = QuoteList( chain );
        const CORE::CString json = header +
            "\"parameters\": [ { \"name\": \"speed\", \"type\": \"float\", \"default\": 1.0, \"min\": 0.0, \"max\": 3.0 },"
            "                  { \"name\": \"moving\", \"type\": \"float\", \"default\": 0.0, \"min\": 0.0, \"max\": 1.0 },"
            "                  { \"name\": \"sway\", \"type\": \"float\", \"default\": 1.0, \"min\": 0.0, \"max\": 2.0 } ],"
            "\"root\": \"locomotion\", \"nodes\": ["
            "{ \"id\": \"sway\", \"kind\": \"procedural\", \"generator\": \"serpentSlither\", \"rootMotion\": false, \"speedParam\": \"speed\","
            "  \"settings\": { \"bones\": " + bones + ", \"frequency\": 0.35, \"wavelength\": 1.2, \"amplitude\": 60, \"amplitudeCurve\": [ 0.2, 0.7, 1.0 ], \"slip\": 1.0 } },"
            "{ \"id\": \"slither\", \"kind\": \"procedural\", \"generator\": \"serpentSlither\", \"speedParam\": \"speed\","
            "  \"settings\": { \"bones\": " + bones + ", \"frequency\": 1.0, \"wavelength\": 0.75, \"amplitude\": 120, \"amplitudeCurve\": [ 0.3, 0.8, 1.0 ], \"verticalLift\": 0.1, \"slip\": 0.35 } },"
            "{ \"id\": \"blend\", \"kind\": \"blend\", \"inputs\": [ \"sway\", \"slither\" ], \"alphaParam\": \"moving\" },"
            "{ \"id\": \"locomotion\", \"kind\": \"layer\", \"base\": \"blend\", \"layers\": [] } ] }";
        AddGraphSource( SOURCEKIND_PROCEDURAL, "slither and sway (" + chain.front() + " .. " + chain.back() + ")",
                        "a wave along the chain: a slow sway while moving is 0, a slither forward at moving 1; speed scales the time", json, CORE::CString::Empty );
    }

    // breathing on the spine
    CORE::CString::StringVector spine;
    if ( GUCEF_NULL != mapping )
    {
        CORE::CString::StringVector bones;
        const char* const humanoidSpine[] = { "humanoid.Spine", "humanoid.Chest", "humanoid.UpperChest" };
        for ( UInt32 i=0; i<3; ++i )
            if ( FindRoleBones( *mapping, &humanoidSpine[ i ], 1, bones ) )
                spine.push_back( bones.front() );
        if ( spine.empty() )
        {
            const char* const otherSpine[] = { "quadruped.Spine", "quadruped.Chest", "bird.Spine", "bird.Chest" };
            for ( UInt32 i=0; i<4; ++i )
                if ( FindRoleBones( *mapping, &otherSpine[ i ], 1, bones ) )
                    spine.push_back( bones.front() );
        }
    }
    if ( !spine.empty() )
    {
        const CORE::CString json = header +
            "\"parameters\": [ { \"name\": \"rate\", \"type\": \"float\", \"default\": 14.0, \"min\": 4.0, \"max\": 40.0 },"
            "                  { \"name\": \"depth\", \"type\": \"float\", \"default\": 1.0, \"min\": 0.0, \"max\": 4.0 } ],"
            "\"root\": \"layers\", \"nodes\": ["
            "{ \"id\": \"pose\", \"kind\": \"externalPose\", \"initial\": \"bind\" },"
            "{ \"id\": \"breathing\", \"kind\": \"modifier\", \"type\": \"breathing\", \"settings\": { \"bones\": " + QuoteList( spine ) +
            ", \"rateParam\": \"rate\", \"depth\": 2.5, \"depthParam\": \"depth\", \"scaleDepth\": 0.01 } },"
            "{ \"id\": \"layers\", \"kind\": \"layer\", \"base\": \"pose\", \"layers\": [], \"post\": [ \"breathing\" ] } ] }";
        AddGraphSource( SOURCEKIND_PROCEDURAL, "breathing", "the spine and chest rise and fall; rate in breaths per minute, depth scales the turn", json, CORE::CString::Empty );
    }

    // look at a point: the chest, neck and head turn to it
    CORE::CString::StringVector look;
    if ( GUCEF_NULL != mapping )
    {
        CORE::CString::StringVector bones;
        const char* const lookRoles[] = { "humanoid.Chest", "humanoid.Neck", "humanoid.Head" };
        for ( UInt32 i=0; i<3; ++i )
            if ( FindRoleBones( *mapping, &lookRoles[ i ], 1, bones ) )
                look.push_back( bones.front() );
        if ( look.empty() || !FindRoleBones( *mapping, &lookRoles[ 2 ], 1, bones ) )
        {
            const char* const otherLook[] = { "quadruped.Neck", "quadruped.Head" };
            look.clear();
            for ( UInt32 i=0; i<2; ++i )
                if ( FindRoleBones( *mapping, &otherLook[ i ], 1, bones ) )
                    look.push_back( bones.front() );
        }
    }
    if ( look.size() >= 2 )
    {
        const CORE::CString json = header +
            "\"parameters\": [ { \"name\": \"look\", \"type\": \"float\", \"default\": 1.0, \"min\": 0.0, \"max\": 1.0 },"
            "                  { \"name\": \"lookTarget\", \"type\": \"vector3\" } ],"
            "\"root\": \"layers\", \"nodes\": ["
            "{ \"id\": \"pose\", \"kind\": \"externalPose\", \"initial\": \"bind\" },"
            "{ \"id\": \"lookAt\", \"kind\": \"modifier\", \"type\": \"lookAt\", \"weightParam\": \"look\", \"settings\": { \"target\": \"lookTarget\", \"chain\": " + QuoteList( look ) +
            ", \"maxAngle\": 100, \"fadeAngle\": 30, \"smoothTime\": 0.12 } },"
            "{ \"id\": \"layers\", \"kind\": \"layer\", \"base\": \"pose\", \"layers\": [], \"post\": [ \"lookAt\" ] } ] }";
        AddGraphSource( SOURCEKIND_PROCEDURAL, "look-at", "the chain up to the head turns to lookTarget (model space); look fades it in and out", json, CORE::CString::Empty );
    }

    // the gaits of a quadruped
    if ( GUCEF_NULL != mapping && GUCEF_NULL != mapping->FindBinding( "quadruped" ) )
    {
        const char* const gaits[] = { "walk", "trot", "gallop" };
        for ( UInt32 g=0; g<3; ++g )
        {
            const CORE::CString json = header +
                "\"profile\": \"quadruped\", \"parameters\": [ { \"name\": \"speed\", \"type\": \"float\", \"default\": 1.0, \"min\": 0.0, \"max\": 3.0 } ],"
                "\"root\": \"gait\", \"nodes\": ["
                "{ \"id\": \"gait\", \"kind\": \"procedural\", \"generator\": \"quadrupedGait\", \"speedParam\": \"speed\", \"settings\": { \"gait\": \"" + CORE::CString( gaits[ g ] ) + "\" } } ] }";
            AddGraphSource( SOURCEKIND_PROCEDURAL, CORE::CString( "quadruped " ) + gaits[ g ], "four legs from the gait table, reached with two-bone IK; speed scales the time", json, CORE::CString::Empty );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::AddGraphFileSources( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TStringVector files;
    if ( !vfs.GetFileList( files, GraphFolder, false, true, "*.animgraph.json" ) )
        return;
    for ( size_t f=0; f<files.size(); ++f )
    {
        const CORE::CString path = files[ f ].HasChar( '/', true ) >= 0 ? files[ f ] : CORE::CString( GraphFolder ) + "/" + files[ f ];
        CORE::CDataNode tree;
        CORE::CString problem;
        ANIMATION::CAnimationGraphDefinition* graph = GUCEF_NEW ANIMATION::CAnimationGraphDefinition();
        if ( !vfs.LoadFile( tree, path, "json" ) || !graph->Read( tree, problem ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelAnimator: The graph file " << path << " cannot be read: " << problem );
            GUCEF_DELETE graph;
            continue;
        }
        // a graph of a profile the mapping does not bind does not play here
        if ( !graph->GetProfileId().IsNULLOrEmpty() && ( m_mapping.IsNULL() || GUCEF_NULL == m_mapping->FindBinding( graph->GetProfileId() ) ) )
        {
            GUCEF_DELETE graph;
            continue;
        }
        if ( !FillMissingClips( *graph ) )
        {
            GUCEF_DELETE graph;
            continue;
        }
        CORE::CString name = files[ f ];
        const Int32 slash = name.HasChar( '/', false );
        if ( slash >= 0 )
            name = name.SubstrFromRange( (UInt32) slash + 1, name.Length() );
        name = name.ReplaceSubstr( ".animgraph.json", CORE::CString::Empty );
        SSource source;
        source.kind = SOURCEKIND_GRAPH;
        source.name = CORE::CString( SourceKindPrefixes[ SOURCEKIND_GRAPH ] ) + name;
        source.description = "the graph file " + path + " (profile " + graph->GetProfileId() + "); clips it names that are not there play as placeholders";
        source.lengthInMs = GraphTimelineLengthInMs;
        source.loops = true;
        source.graph = Share( graph );
        source.origin = path;
        m_sources.push_back( source );
    }
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::FillMissingClips( ANIMATION::CAnimationGraphDefinition& graph ) const
{GUCEF_TRACE;

    CORE::CString::StringSet missing;
    if ( graph.HasAllClips( &missing ) )
        return true;
    // the clips that are there are read; the others play as placeholders
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const ANIMATION::CAnimationResourceLoader loader;
    CORE::CString::StringSet::const_iterator i = missing.begin();
    while ( i != missing.end() )
    {
        ANIMATION::TAnimationClipPtr clip;
        if ( vfs.FileExists( *i ) && loader.LoadClip( *i, clip ) )
        {
            graph.SetClip( *i, clip );
            ++i;
            continue;
        }
        Int32 motion = ANIMATION::CHumanoidPlaceholderClips::FindMotion( *i );
        if ( motion < 0 )
            motion = ANIMATION::CHumanoidPlaceholderClips::FindMotion( "idle" );
        const ANIMATION::TAnimationClipPtr placeholder = ANIMATION::CHumanoidPlaceholderClips::Create( (UInt32) motion );
        if ( placeholder.IsNULL() )
            return false;
        graph.SetClip( *i, placeholder );
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CModelAnimator::TSourceVector&
CModelAnimator::GetSources( void ) const
{GUCEF_TRACE;

    return m_sources;
}

/*-------------------------------------------------------------------------*/

Int32
CModelAnimator::FindSource( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sources.size(); ++i )
        if ( m_sources[ i ].name.Equals( name, false ) )
            return (Int32) i;
    const CORE::CString lower = name.Lowercase();
    for ( size_t i=0; i<m_sources.size(); ++i )
        if ( m_sources[ i ].name.Lowercase().HasSubstr( lower ) >= 0 )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CModelAnimator::GetSelected( void ) const
{GUCEF_TRACE;

    return m_selected;
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::Unbind( void )
{GUCEF_TRACE;

    m_player.Unbind();
    UnbindCompanions();
    m_graph.Release();
    m_layerClipPaths.clear();
    m_hasTime = false;
    m_time = 0.0;
    m_rootMotion = ANIMATION::SRootMotionSample();
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::Select( Int32 index, CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity || index >= (Int32) m_sources.size() )
    {
        problem = GUCEF_NULL == m_entity ? "no model with a skeleton is shown" : "there is no such animation";
        return false;
    }
    // the effects of the clip events of what played end with it
    m_fx.OnClipEnded( -1, false );
    Unbind();
    m_eventLog.clear();
    if ( index < 0 )
    {
        UnbindAnimated();
        m_selected = -1;
        return true;
    }
    if ( !m_animated.IsBound() )
    {
        if ( !m_animated.Bind( m_entity, m_skeleton ) )
        {
            problem = "the skeleton of the model cannot be driven";
            return false;
        }
        // the sockets follow the bones from now on
        BindEffects();
    }
    if ( m_layerClip.IsNULLOrEmpty() || index != m_selected )
        m_layerClip.Clear();
    m_selected = index;
    if ( !BindSelected( problem ) )
    {
        Unbind();
        UnbindAnimated();
        m_selected = -1;
        return false;
    }
    SetTime( 0.0, false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::BindSelected( CORE::CString& problem )
{GUCEF_TRACE;

    const SSource& source = m_sources[ m_selected ];
    if ( !source.clip.IsNULL() )
    {
        const bool roleSpace = ANIMATION::ANIMATIONCLIPSPACE_ROLE == source.clip->GetInfo().space;
        if ( roleSpace && ( m_mapping.IsNULL() || GUCEF_NULL == m_mapping->FindBinding( source.clip->GetInfo().profileId ) ) )
        {
            problem = "the clip is for the profile " + source.clip->GetInfo().profileId + ", which the rig mapping does not bind (Rig, Map rig...)";
            return false;
        }
        ANIMATION::TClipBindingPtr binding;
        if ( !m_bindings->ObtainClipBinding( source.clip, m_skeleton, m_mapping, binding ) || !m_player.Bind( binding ) )
        {
            problem = "the clip cannot be bound to the skeleton";
            return false;
        }
        m_player.SetLoopMode( source.loops ? ANIMATION::ANIMATIONLOOPMODE_LOOP : ANIMATION::ANIMATIONLOOPMODE_CLAMPFOREVER );
        m_player.SetRootMotionMode( ANIMATION::ROOTMOTIONMODE_IN_PLACE == m_rootMotionMode ? ANIMATION::ROOTMOTIONMODE_IN_PLACE : m_rootMotionMode );
        return BindCompanions( source, problem );
    }

    // a graph: the layer clip, when chosen, replaces the clips of the layers
    ANIMATION::TAnimationGraphDefinitionPtr definition = source.graph;
    const ANIMATION::CAnimationGraphDefinition& graph = *source.graph;
    CORE::CString::StringSet layerInputs;
    for ( UInt32 n=0; n<graph.GetNodeCount(); ++n )
    {
        const ANIMATION::CAnimationGraphNodeDefinition& node = graph.GetNode( n );
        const CORE::CDataNode* layers = "layer" == node.kind ? node.GetChild( "layers" ) : GUCEF_NULL;
        if ( GUCEF_NULL == layers )
            continue;
        CORE::CDataNode::const_iterator l = layers->ConstBegin();
        while ( l != layers->ConstEnd() )
        {
            const CORE::CString input = (*l)->GetAttributeValueOrChildValueByName( "input" ).AsString();
            if ( !input.IsNULLOrEmpty() )
                layerInputs.insert( input );
            ++l;
        }
    }
    for ( UInt32 n=0; n<graph.GetNodeCount(); ++n )
    {
        const ANIMATION::CAnimationGraphNodeDefinition& node = graph.GetNode( n );
        if ( "clip" == node.kind && layerInputs.end() != layerInputs.find( node.id ) )
            m_layerClipPaths.push_back( node.GetString( "clip" ) );
    }
    if ( !m_layerClip.IsNULLOrEmpty() && !m_layerClipPaths.empty() )
    {
        const Int32 motion = ANIMATION::CHumanoidPlaceholderClips::FindMotion( m_layerClip );
        const ANIMATION::TAnimationClipPtr clip = motion >= 0 ? ANIMATION::CHumanoidPlaceholderClips::Create( (UInt32) motion ) : ANIMATION::TAnimationClipPtr();
        if ( clip.IsNULL() )
        {
            problem = "there is no placeholder motion " + m_layerClip;
            return false;
        }
        ANIMATION::CAnimationGraphDefinition* copy = GUCEF_NEW ANIMATION::CAnimationGraphDefinition( graph );
        for ( size_t p=0; p<m_layerClipPaths.size(); ++p )
            copy->SetClip( m_layerClipPaths[ p ], clip );
        definition = Share( copy );
    }
    m_graph.SetRootMotionMode( ANIMATION::ROOTMOTIONMODE_IN_PLACE == m_rootMotionMode ? ANIMATION::ROOTMOTIONMODE_IN_PLACE : ANIMATION::ROOTMOTIONMODE_EXTRACT );
    if ( !m_graph.Instantiate( definition, m_skeleton, m_mapping, m_bindings, &problem ) )
    {
        problem = "the graph cannot be made for this skeleton: " + problem;
        return false;
    }
    // a look-at target starts in front of the head
    ANIMATION::CAnimationParameterBlock& parameters = m_graph.GetParameters();
    for ( UInt32 p=0; p<parameters.GetParameterCount(); ++p )
    {
        if ( ANIMATION::ANIMATIONPARAMETERTYPE_VECTOR3 != parameters.GetType( p ) )
            continue;
        Float32 height = 1.0f;
        Float32 forward = 1.0f;
        if ( GUCEF_NULL != m_entity && m_entity->getMesh() )
        {
            const Ogre::AxisAlignedBox& box = m_entity->getMesh()->getBounds();
            if ( box.isFinite() )
            {
                height = box.getMaximum().y * 0.85f;
                forward = box.getSize().length() * 0.6f;
            }
        }
        parameters.SetVector3( p, 0.0f, height, forward );
    }
    m_parameters = parameters;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::AddLibraryClip( const CORE::CString& origin, const ANIMATION::TAnimationClipPtr& clip, Int32& index, CORE::CString& problem,
                                const TClipPtrVector* companions )
{GUCEF_TRACE;

    index = -1;
    if ( clip.IsNULL() || GUCEF_NULL == m_entity )
    {
        problem = clip.IsNULL() ? "no clip" : "no model with a skeleton is shown";
        return false;
    }
    for ( size_t i=0; i<m_sources.size(); ++i )
    {
        if ( SOURCEKIND_LIBRARY_CLIP == m_sources[ i ].kind && m_sources[ i ].origin == origin )
        {
            index = (Int32) i;
            return true;
        }
    }
    const ANIMATION::CAnimationClipInfo& info = clip->GetInfo();
    if ( ANIMATION::ANIMATIONCLIPSPACE_ROLE == info.space && ( m_mapping.IsNULL() || GUCEF_NULL == m_mapping->FindBinding( info.profileId ) ) )
    {
        problem = "the clip is for the profile " + info.profileId + ", which the rig mapping of the model does not bind";
        return false;
    }
    SSource source;
    source.kind = SOURCEKIND_LIBRARY_CLIP;
    source.name = CORE::CString( SourceKindPrefixes[ SOURCEKIND_LIBRARY_CLIP ] ) + ( info.name.IsNULLOrEmpty() ? origin : info.name );
    for ( UInt32 n=2; FindSource( source.name ) >= 0 && m_sources[ FindSource( source.name ) ].name.Equals( source.name, false ); ++n )
        source.name = CORE::CString( SourceKindPrefixes[ SOURCEKIND_LIBRARY_CLIP ] ) + info.name + " " + CORE::UInt32ToString( n );
    source.description = "the library clip " + origin + ( ANIMATION::ANIMATIONCLIPSPACE_ROLE == info.space ? ", retargeted from the profile " + info.profileId : CORE::CString( ", skeleton space" ) );
    source.lengthInMs = (UInt32) ( info.duration * 1000.0f + 0.5f );
    source.loops = info.loop;
    source.clip = clip;
    source.origin = origin;
    if ( GUCEF_NULL != companions )
    {
        for ( size_t c=0; c<companions->size(); ++c )
        {
            const ANIMATION::TAnimationClipPtr& companion = (*companions)[ c ];
            if ( companion.IsNULL() || ANIMATION::ANIMATIONCLIPSPACE_ROLE != companion->GetInfo().space || companion->GetInfo().profileId == info.profileId ||
                 m_mapping.IsNULL() || GUCEF_NULL == m_mapping->FindBinding( companion->GetInfo().profileId ) )
                continue;
            source.companions.push_back( companion );
            source.description += ", with the " + companion->GetInfo().profileId + " clip of the set";
        }
    }
    m_libraryClips.push_back( source );
    m_sources.push_back( source );
    index = (Int32) m_sources.size() - 1;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::UnbindCompanions( void )
{GUCEF_TRACE;

    for ( size_t c=0; c<m_companionPlayers.size(); ++c )
    {
        m_companionPlayers[ c ]->Unbind();
        GUCEF_DELETE m_companionPlayers[ c ];
    }
    m_companionPlayers.clear();
    m_companionBones.clear();
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::BindCompanions( const SSource& source, CORE::CString& problem )
{GUCEF_TRACE;

    UnbindCompanions();
    for ( size_t c=0; c<source.companions.size(); ++c )
    {
        const ANIMATION::TAnimationClipPtr& clip = source.companions[ c ];
        const ANIMATION::CRigMapping::SBinding* binding = m_mapping.IsNULL() ? GUCEF_NULL : m_mapping->FindBinding( clip->GetInfo().profileId );
        ANIMATION::TClipBindingPtr clipBinding;
        if ( GUCEF_NULL == binding || !m_bindings->ObtainClipBinding( clip, m_skeleton, m_mapping, clipBinding ) )
        {
            problem = "the " + clip->GetInfo().profileId + " clip of the set cannot be bound to the skeleton";
            return false;
        }
        ANIMATION::CAnimationPlayer* player = GUCEF_NEW ANIMATION::CAnimationPlayer();
        if ( !player->Bind( clipBinding ) )
        {
            GUCEF_DELETE player;
            problem = "the " + clip->GetInfo().profileId + " clip of the set cannot be bound to the skeleton";
            return false;
        }
        player->SetLoopMode( source.loops ? ANIMATION::ANIMATIONLOOPMODE_LOOP : ANIMATION::ANIMATIONLOOPMODE_CLAMPFOREVER );
        player->SetRootMotionMode( ANIMATION::ROOTMOTIONMODE_IN_PLACE );
        // the bones of its profile: the bones of its roles and chains
        GUCEF::vector< UInt32 > bones;
        ANIMATION::CRigMapping::TRoleToBoneMap::const_iterator r = binding->roles.begin();
        for ( ; r != binding->roles.end(); ++r )
        {
            const Int32 bone = m_skeleton->FindBone( (*r).second );
            if ( bone >= 0 )
                bones.push_back( (UInt32) bone );
        }
        ANIMATION::CRigMapping::TChainMap::const_iterator chain = binding->chains.begin();
        for ( ; chain != binding->chains.end(); ++chain )
            for ( size_t b=0; b<(*chain).second.size(); ++b )
            {
                const Int32 bone = m_skeleton->FindBone( (*chain).second[ b ] );
                if ( bone >= 0 )
                    bones.push_back( (UInt32) bone );
            }
        m_companionPlayers.push_back( player );
        m_companionBones.push_back( bones );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::SetAssetClips( const TSourceVector& clips )
{GUCEF_TRACE;

    if ( clips.empty() && m_assetClips.empty() )
        return;
    m_assetClips = clips;
    if ( GUCEF_NULL == m_entity || m_skeleton.IsNULL() )
        return;
    const CORE::CString selected = m_selected >= 0 && m_selected < (Int32) m_sources.size() ? m_sources[ m_selected ].name : CORE::CString::Empty;
    const Float64 time = m_time;
    Unbind();
    m_selected = -1;
    if ( GUCEF_NULL != m_bindings )
        m_bindings->Clear();
    ListSources();
    CORE::CString ignored;
    for ( size_t i=0; i<m_sources.size() && !selected.IsNULLOrEmpty(); ++i )
    {
        if ( m_sources[ i ].name != selected )
            continue;
        if ( Select( (Int32) i, ignored ) )
            SetTime( time, false );
        return;
    }
    if ( !selected.IsNULLOrEmpty() && m_animated.IsBound() )
        m_animated.Unbind( true );
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::SetAuthoredClip( const ANIMATION::TAnimationClipPtr& clip, Int32& index, CORE::CString& problem )
{GUCEF_TRACE;

    index = -1;
    if ( clip.IsNULL() || GUCEF_NULL == m_entity )
    {
        problem = clip.IsNULL() ? "no clip" : "no model with a skeleton is shown";
        return false;
    }
    const ANIMATION::TAnimationClipPtr previous = m_hasAuthored ? m_authored.clip : ANIMATION::TAnimationClipPtr();
    const ANIMATION::CAnimationClipInfo& info = clip->GetInfo();
    m_authored.kind = SOURCEKIND_AUTHORED;
    m_authored.name = CORE::CString( SourceKindPrefixes[ SOURCEKIND_AUTHORED ] ) + ( info.name.IsNULLOrEmpty() ? CORE::CString( "new clip" ) : info.name );
    m_authored.description = "the clip being authored: pose the model in joint edit Pose, key it on the time line, save it to the clip library";
    m_authored.lengthInMs = (UInt32) ( info.duration * 1000.0f + 0.5f );
    m_authored.loops = info.loop;
    m_authored.clip = clip;
    m_hasAuthored = true;
    for ( size_t i=0; i<m_sources.size(); ++i )
        if ( SOURCEKIND_AUTHORED == m_sources[ i ].kind )
            index = (Int32) i;
    if ( index < 0 )
    {
        m_sources.push_back( m_authored );
        index = (Int32) m_sources.size() - 1;
    }
    else
        m_sources[ index ] = m_authored;

    bool ok = true;
    if ( m_selected == index )
    {
        // shown at the same time with the new keys
        Float64 time = m_time;
        if ( time > 0.001 * m_authored.lengthInMs )
            time = 0.001 * m_authored.lengthInMs;
        Unbind();
        if ( !BindSelected( problem ) )
        {
            Unbind();
            UnbindAnimated();
            m_selected = -1;
            ok = false;
        }
        else
            SetTime( time, false );     // not continuous: the effects of the edited events are replayed at once
    }
    if ( !previous.IsNULL() && previous != clip && GUCEF_NULL != m_bindings )
        m_bindings->RemoveClip( previous );
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::ClearAuthoredClip( void )
{GUCEF_TRACE;

    if ( !m_hasAuthored )
        return;
    const Int32 index = GetAuthoredIndex();
    if ( index >= 0 && index == m_selected )
    {
        CORE::CString ignored;
        Select( -1, ignored );
    }
    if ( index >= 0 )
    {
        m_sources.erase( m_sources.begin() + index );
        if ( m_selected > index )
            --m_selected;
    }
    if ( GUCEF_NULL != m_bindings && !m_authored.clip.IsNULL() )
        m_bindings->RemoveClip( m_authored.clip );
    m_authored = SSource();
    m_hasAuthored = false;
}

/*-------------------------------------------------------------------------*/

Int32
CModelAnimator::GetAuthoredIndex( void ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sources.size(); ++i )
        if ( SOURCEKIND_AUTHORED == m_sources[ i ].kind )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::ReadDisplayedPose( ANIMATION::CPose& pose ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity || m_skeleton.IsNULL() || GUCEF_NULL == m_entity->getSkeleton() )
        return false;
    Ogre::SkeletonInstance* skeleton = m_entity->getSkeleton();
    m_skeleton->GetBindPose( pose );
    for ( UInt32 b=0; b<m_skeleton->GetBoneCount(); ++b )
    {
        const CORE::CString& name = m_skeleton->GetBone( b ).name;
        if ( !skeleton->hasBone( name.STL_String() ) )
            continue;
        const Ogre::Bone* bone = skeleton->getBone( name.STL_String() );
        pose.SetRotation( b, ANIMPLUGINOGRE::ToMathQuaternion( bone->getOrientation() ) );
        pose.SetTranslation( b, ANIMPLUGINOGRE::ToMathVector( bone->getPosition() ) );
        pose.SetScale( b, ANIMPLUGINOGRE::ToMathVector( bone->getScale() ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::SetTime( Float64 seconds, bool continuous )
{GUCEF_TRACE;

    if ( m_selected < 0 || m_selected >= (Int32) m_sources.size() || !m_animated.IsBound() )
        return;
    const SSource& source = m_sources[ m_selected ];
    bool stepped = false;       // a graph ran on from the time before: its event buffer holds the events of this step
    if ( m_player.IsBound() )
    {
        m_player.EvaluateAt( seconds, m_pose );
        // the clips played with it, each on the bones of its profile
        for ( size_t c=0; c<m_companionPlayers.size(); ++c )
        {
            m_companionPlayers[ c ]->EvaluateAt( seconds, m_companionPose );
            const GUCEF::vector< UInt32 >& bones = m_companionBones[ c ];
            for ( size_t b=0; b<bones.size(); ++b )
                m_pose.SetTransform( bones[ b ], m_companionPose.GetTransform( bones[ b ] ) );
        }
        m_rootMotion = ANIMATION::ROOTMOTIONMODE_IN_PLACE == m_rootMotionMode ? ANIMATION::SRootMotionSample() : m_player.GetRootMotionAt( seconds );
    }
    else if ( m_graph.IsInstantiated() )
    {
        Float64 dt = seconds - m_time;
        if ( dt < 0.0 )
            dt += 0.001 * source.lengthInMs;
        if ( continuous && m_hasTime && dt >= 0.0 && dt <= LongestStep )
        {
            m_graph.Update( (Float32) dt );
            CollectEvents();
            m_graph.Evaluate( m_pose );
            stepped = true;
        }
        else
        {
            m_parameters.CopyValuesFrom( m_graph.GetParameters() );
            m_parameters.ClearTriggers();
            m_graph.EvaluateAt( seconds, m_parameters, m_pose );
        }
        m_rootMotion = ANIMATION::ROOTMOTIONMODE_IN_PLACE == m_rootMotionMode ? ANIMATION::SRootMotionSample() : m_graph.GetRootMotion().GetTotal();
        if ( ANIMATION::ROOTMOTIONMODE_APPLY_TO_ROOT == m_rootMotionMode )
            AddRootMotion( m_rootMotion );
    }
    else
        return;
    FeedEffects( seconds, m_player.IsBound() ? continuous : stepped );
    m_time = seconds;
    m_hasTime = true;
    Apply();
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::AddRootMotion( const ANIMATION::SRootMotionSample& total )
{GUCEF_TRACE;

    // the roots of the skeleton carry the motion in the space of the model (+Y up)
    const TQuaternion yaw = ANIMATION::CProceduralSetup::AxisAngle( TVector( 0.0f, 1.0f, 0.0f ), total.yaw );
    const TVector offset( total.x, total.y, total.z );
    const Int32* parents = m_skeleton->GetParentArray();
    for ( UInt32 b=0; b<m_pose.GetBoneCount(); ++b )
    {
        if ( parents[ b ] >= 0 )
            continue;
        m_pose.SetRotation( b, yaw * m_pose.GetRotation( b ) );
        m_pose.SetTranslation( b, yaw * m_pose.GetTranslation( b ) + offset );
    }
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::Apply( void )
{GUCEF_TRACE;

    m_animated.ApplyPose( m_pose );
    // the sockets of the effects follow the same pose (the player places the effects on its next update)
    if ( m_socketsOnBones && m_sockets.IsBound() )
        m_sockets.UpdatePose( m_pose );
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::CollectEvents( void )
{GUCEF_TRACE;

    const ANIMATION::CAnimationEventBuffer& events = m_graph.GetEventBuffer();
    for ( UInt32 e=0; e<events.GetCount(); ++e )
    {
        const ANIMATION::CAnimationEventBuffer::SRecord& record = events.GetRecord( e );
        if ( m_eventLog.size() >= EventLogSize )
            m_eventLog.erase( m_eventLog.begin() );
        const CORE::CString& name = ANIMATION::CAnimationGlobal::Instance()->GetNameTable().GetName( record.id );
        m_eventLog.push_back( name + " at " + CORE::FloatToString( record.time ) + " s of " + ( GUCEF_NULL != record.clip ? record.clip->GetInfo().name : CORE::CString( "a clip" ) ) );
    }
}

/*-------------------------------------------------------------------------*/

Float64
CModelAnimator::GetTime( void ) const
{GUCEF_TRACE;

    return m_time;
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::GetMorphWeights( CORE::CString::StringVector& names, GUCEF::vector< Float32 >& weights ) const
{GUCEF_TRACE;

    names.clear();
    weights.clear();
    if ( m_selected < 0 || m_selected >= (Int32) m_sources.size() || m_sources[ m_selected ].clip.IsNULL() )
        return false;
    const SSource& source = m_sources[ m_selected ];
    const ANIMATION::CAnimationClip& clip = *source.clip;
    const Float32 time = ANIMATION::CTrackSampler::WrapTime( m_time, clip.GetInfo().duration, source.loops ? ANIMATION::ANIMATIONLOOPMODE_LOOP : ANIMATION::ANIMATIONLOOPMODE_CLAMPFOREVER );
    const UInt32 trackCount = clip.GetTrackCount();
    for ( UInt32 t=0; t<trackCount; ++t )
    {
        const ANIMATION::CAnimationClip::STrackEntry& entry = clip.GetTrackEntry( t );
        if ( ANIMATION::ANIMATIONTRACKCHANNEL_SCALAR != entry.channel )
            continue;
        const ANIMATION::CScalarTrack* track = clip.GetScalarTrack( t );
        if ( GUCEF_NULL == track )
            continue;
        names.push_back( entry.target );
        weights.push_back( ANIMATION::CTrackSampler::SampleScalar( *track, time ) );
    }
    return !names.empty();
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CAnimationParameterBlock*
CModelAnimator::GetParameters( void ) const
{GUCEF_TRACE;

    return m_graph.IsInstantiated() ? &m_graph.GetParameters() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::SetParameter( const CORE::CString& name, const CORE::CString& value, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_graph.IsInstantiated() )
    {
        problem = "the animation that plays is not a graph: it has no parameters";
        return false;
    }
    ANIMATION::CAnimationParameterBlock& parameters = m_graph.GetParameters();
    const UInt32 index = parameters.GetParameterIndex( name );
    if ( ANIMATION::CAnimationParameterBlock::InvalidIndex == index )
    {
        problem = "the graph has no parameter " + name;
        return false;
    }
    bool done = false;
    switch ( parameters.GetType( index ) )
    {
        case ANIMATION::ANIMATIONPARAMETERTYPE_FLOAT: done = parameters.SetFloat( index, CORE::StringToFloat( value ) ); break;
        case ANIMATION::ANIMATIONPARAMETERTYPE_INT: done = parameters.SetInt( index, CORE::StringToInt32( value ) ); break;
        case ANIMATION::ANIMATIONPARAMETERTYPE_BOOL: done = parameters.SetBool( index, CORE::StringToBool( value, false ) ); break;
        case ANIMATION::ANIMATIONPARAMETERTYPE_TRIGGER: done = parameters.SetTrigger( index ); break;
        case ANIMATION::ANIMATIONPARAMETERTYPE_VECTOR2:
        case ANIMATION::ANIMATIONPARAMETERTYPE_VECTOR3:
        {
            const CORE::CString::StringVector parts = value.ReplaceChar( ',', ' ' ).ParseElements( ' ', false );
            if ( parts.size() < 2 )
                break;
            const Float32 x = CORE::StringToFloat( parts[ 0 ] );
            const Float32 y = CORE::StringToFloat( parts[ 1 ] );
            const Float32 z = parts.size() > 2 ? CORE::StringToFloat( parts[ 2 ] ) : 0.0f;
            done = ANIMATION::ANIMATIONPARAMETERTYPE_VECTOR2 == parameters.GetType( index ) ? parameters.SetVector2( index, x, y ) : parameters.SetVector3( index, x, y, z );
            break;
        }
        default:
            break;
    }
    if ( !done )
    {
        problem = "the value " + value + " does not suit the parameter " + name;
        return false;
    }
    // a paused view shows the new value at once; a playing one with the next frame
    m_parameters.CopyValuesFrom( parameters );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CModelAnimator::GetParameterText( UInt32 index ) const
{GUCEF_TRACE;

    if ( !m_graph.IsInstantiated() || index >= m_graph.GetParameters().GetParameterCount() )
        return CORE::CString::Empty;
    const ANIMATION::CAnimationParameterBlock& parameters = m_graph.GetParameters();
    switch ( parameters.GetType( index ) )
    {
        case ANIMATION::ANIMATIONPARAMETERTYPE_FLOAT: return CORE::FloatToString( parameters.GetFloat( index ) );
        case ANIMATION::ANIMATIONPARAMETERTYPE_INT: return CORE::Int32ToString( parameters.GetInt( index ) );
        case ANIMATION::ANIMATIONPARAMETERTYPE_BOOL: return parameters.GetBool( index ) ? "on" : "off";
        case ANIMATION::ANIMATIONPARAMETERTYPE_TRIGGER: return parameters.IsTriggerSet( index ) ? "set" : "-";
        default:
        {
            Float32 x = 0.0f, y = 0.0f, z = 0.0f;
            parameters.GetVector( index, x, y, z );
            return CORE::FloatToString( x ) + " " + CORE::FloatToString( y ) + " " + CORE::FloatToString( z );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::SetRootMotionMode( ANIMATION::TRootMotionMode mode )
{GUCEF_TRACE;

    if ( mode >= ANIMATION::ROOTMOTIONMODE_COUNT || mode == m_rootMotionMode )
        return;
    m_rootMotionMode = mode;
    if ( m_player.IsBound() )
        m_player.SetRootMotionMode( mode );
    if ( m_graph.IsInstantiated() )
        m_graph.SetRootMotionMode( ANIMATION::ROOTMOTIONMODE_IN_PLACE == mode ? ANIMATION::ROOTMOTIONMODE_IN_PLACE : ANIMATION::ROOTMOTIONMODE_EXTRACT );
    if ( m_hasTime )
        SetTime( m_time, false );
}

/*-------------------------------------------------------------------------*/

ANIMATION::TRootMotionMode
CModelAnimator::GetRootMotionMode( void ) const
{GUCEF_TRACE;

    return m_rootMotionMode;
}

/*-------------------------------------------------------------------------*/

const char*
CModelAnimator::GetRootMotionModeName( ANIMATION::TRootMotionMode mode )
{GUCEF_TRACE;

    switch ( mode )
    {
        case ANIMATION::ROOTMOTIONMODE_IN_PLACE: return "In place";
        case ANIMATION::ROOTMOTIONMODE_EXTRACT: return "Extract";
        case ANIMATION::ROOTMOTIONMODE_APPLY_TO_ROOT: return "Apply";
        default: return "";
    }
}

/*-------------------------------------------------------------------------*/

ANIMATION::SRootMotionSample
CModelAnimator::GetRootMotionTotal( void ) const
{GUCEF_TRACE;

    return m_rootMotion;
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::SetLayerClip( const CORE::CString& motion, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_graph.IsInstantiated() || m_layerClipPaths.empty() )
    {
        problem = "the animation that plays is not a graph with a clip in a layer";
        return false;
    }
    if ( !motion.IsNULLOrEmpty() && ANIMATION::CHumanoidPlaceholderClips::FindMotion( motion ) < 0 )
    {
        problem = "there is no placeholder motion " + motion;
        return false;
    }
    m_layerClip = motion;
    const Int32 selected = m_selected;
    const Float64 time = m_time;
    Unbind();
    if ( !BindSelected( problem ) )
    {
        m_layerClip.Clear();
        Unbind();
        BindSelected( problem );
        SetTime( time, false );
        return false;
    }
    m_selected = selected;
    SetTime( time, false );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CModelAnimator::GetLayerClip( void ) const
{GUCEF_TRACE;

    return m_layerClip;
}

/*-------------------------------------------------------------------------*/

bool
CModelAnimator::HasLayerClip( void ) const
{GUCEF_TRACE;

    return m_graph.IsInstantiated() && !m_layerClipPaths.empty();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CModelAnimator::GetEventLog( void ) const
{GUCEF_TRACE;

    return m_eventLog;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CModelAnimator::DescribeState( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return "no skeleton";
    CORE::CString text = CORE::UInt32ToString( (UInt32) m_sources.size() ) + " animations; mapping " + DescribeMapping() + "; ";
    if ( m_selected < 0 )
        return text + "nothing plays (bind pose)";
    const SSource& source = m_sources[ m_selected ];
    text += "plays " + source.name + " at " + CORE::FloatToString( (Float32) m_time ) + " s";
    const ANIMATION::CAnimationParameterBlock* parameters = GetParameters();
    if ( GUCEF_NULL != parameters )
    {
        text += "; parameters";
        for ( UInt32 p=0; p<parameters->GetParameterCount(); ++p )
            text += CORE::CString( 0 == p ? " " : ", " ) + parameters->GetParameterInfo( p ).name + "=" + GetParameterText( p );
    }
    if ( !m_layerClip.IsNULLOrEmpty() )
        text += "; layer clip " + m_layerClip;
    text += CORE::CString( "; root motion " ) + GetRootMotionModeName( m_rootMotionMode );
    if ( ANIMATION::ROOTMOTIONMODE_IN_PLACE != m_rootMotionMode )
        text += " (x " + CORE::FloatToString( m_rootMotion.x ) + ", z " + CORE::FloatToString( m_rootMotion.z ) + ", yaw " + CORE::FloatToString( m_rootMotion.yaw * 57.29578f ) + " degrees)";
    return text;
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::SetEffectPlayer( PLUGINGLUE::OGRE::CEffectPlayer* player )
{GUCEF_TRACE;

    if ( player == m_fxPlayer )
        return;
    UnbindEffects();
    m_fxPlayer = player;
    m_fx.SetPlayer( player );
    BindEffects();
    // the events of the clip up to the time it shows play their effects at once
    if ( GUCEF_NULL != m_fxPlayer && 0 != m_fxTarget && m_hasTime && m_player.IsBound() &&
         m_selected >= 0 && m_selected < (Int32) m_sources.size() && !m_sources[ m_selected ].clip.IsNULL() )
        m_fx.SeekTo( *m_sources[ m_selected ].clip, (Float32) m_player.GetPositionAt( m_time ) );
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRE::CEffectPlayer*
CModelAnimator::GetEffectPlayer( void ) const
{GUCEF_TRACE;

    return m_fxPlayer;
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRE::TEffectTargetId
CModelAnimator::GetEffectTarget( void ) const
{GUCEF_TRACE;

    return m_fxTarget;
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::SetSocketSet( const ANIMATION::CSocketSet& sockets )
{GUCEF_TRACE;

    m_socketSet = sockets;
    BindEffects();
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CSocketSet&
CModelAnimator::GetSocketSet( void ) const
{GUCEF_TRACE;

    return m_socketSet;
}

/*-------------------------------------------------------------------------*/

const ANIMPLUGINOGRE::COgreSocketAttacher&
CModelAnimator::GetSocketAttacher( void ) const
{GUCEF_TRACE;

    return m_sockets;
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::BindEffects( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_fxPlayer || !m_fxPlayer->IsInitialized() || GUCEF_NULL == m_entity || GUCEF_NULL == m_entity->getParentSceneNode() )
        return;

    // the sockets on the bones while the skeleton is driven, else those on the model origin
    m_sockets.Unbind();
    m_socketsOnBones = false;
    bool bound = false;
    if ( m_animated.IsBound() )
    {
        bound = m_sockets.Bind( m_animated, m_socketSet, m_mapping.GetPointer(), 0.0f );
        m_socketsOnBones = bound;
        if ( bound && m_hasTime && !m_skeleton.IsNULL() && m_pose.GetBoneCount() == m_skeleton->GetBoneCount() )
            m_sockets.UpdatePose( m_pose );
    }
    if ( !bound )
        bound = m_sockets.BindStatic( *m_entity, m_socketSet, 0.0f );

    PLUGINGLUE::OGRE::CEffectTarget target;
    if ( bound )
        target = m_sockets.MakeTarget();
    else
    {
        target = PLUGINGLUE::OGRE::CEffectTarget( m_entity->getParentSceneNode(), m_entity->getBoundingRadius() > 0.0f ? m_entity->getBoundingRadius() : 1.0f );
        target.entities.push_back( m_entity );
    }
    if ( 0 != m_fxTarget && m_fxPlayer->IsTarget( m_fxTarget ) )
        m_fxPlayer->UpdateTarget( m_fxTarget, target );
    else
        m_fxTarget = m_fxPlayer->RegisterTarget( target );
    m_fx.SetPlayer( m_fxPlayer );
    m_fx.SetTarget( m_fxTarget );
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::UnbindEffects( void )
{GUCEF_TRACE;

    m_fx.Reset( true );
    if ( GUCEF_NULL != m_fxPlayer && 0 != m_fxTarget )
        m_fxPlayer->ReleaseTarget( m_fxTarget );
    m_fxTarget = 0;
    m_fx.SetTarget( 0 );
    m_sockets.Unbind();
    m_socketsOnBones = false;
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::UnbindAnimated( void )
{GUCEF_TRACE;

    // the sockets read the bound skeleton: they go first, and come back on the model origin
    if ( m_socketsOnBones )
    {
        m_sockets.Unbind();
        m_socketsOnBones = false;
    }
    if ( m_animated.IsBound() )
        m_animated.Unbind( true );
    BindEffects();
}

/*-------------------------------------------------------------------------*/

void
CModelAnimator::FeedEffects( Float64 seconds, bool continuous )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_fxPlayer || 0 == m_fxTarget || m_selected < 0 || m_selected >= (Int32) m_sources.size() )
        return;
    const SSource& source = m_sources[ m_selected ];
    if ( m_player.IsBound() && !source.clip.IsNULL() )
    {
        const ANIMATION::CAnimationClip& clip = *source.clip;
        const Float32 clipTime = (Float32) m_player.GetPositionAt( seconds );
        if ( !continuous || !m_hasTime )
        {
            // a scrub, a step or a pause: the effects of the events up to the time, at their ages
            m_fx.SeekTo( clip, clipTime );
            return;
        }
        // the events of the step (m_time, seconds], across the loop of the clip in the order they are passed
        const Float32 before = (Float32) m_player.GetPositionAt( m_time );
        const ANIMATION::CAnimationEventTrack& track = clip.GetEvents();
        const UInt32 count = track.GetEventCount();
        m_clipEvents.Clear();
        if ( clipTime >= before )
        {
            for ( UInt32 e=0; e<count; ++e )
                if ( track.GetEvent( e ).time > before && track.GetEvent( e ).time <= clipTime )
                    m_clipEvents.AddEvent( clip, e, 1.0f, 0 );
        }
        else
        {
            for ( UInt32 e=0; e<count; ++e )
                if ( track.GetEvent( e ).time > before )
                    m_clipEvents.AddEvent( clip, e, 1.0f, 0 );
            for ( UInt32 e=0; e<count; ++e )
                if ( track.GetEvent( e ).time <= clipTime )
                    m_clipEvents.AddEvent( clip, e, 1.0f, 0 );
        }
        if ( m_clipEvents.GetCount() > 0 )
            m_fx.Consume( m_clipEvents, clipTime );
        return;
    }
    if ( m_graph.IsInstantiated() )
    {
        // a graph runs on: the events its update collected; a jump forgets what its clips started
        if ( continuous )
            m_fx.Consume( m_graph.GetEventBuffer(), (Float32) seconds );
        else
            m_fx.Reset( true );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
