/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#include "OgreHlmsManager.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreItem.h"
#include "OgreMath.h"
#include "OgreMeshManager2.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubItem.h"
#include "OgreSubMesh2.h"


#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#include "animpluginOGRENEXT_COgreNextCrowd.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A kind of characters */
class COgreNextCrowd::CMeshSet
{
    public:

    typedef GUCEF::vector< COgreNextCrowdMaterial* >    TMaterialVector;
    typedef GUCEF::vector< MATH::TFloat32Matrix4D >     TMatrixVector;

    explicit CMeshSet( const CCrowdClipBaker& c )
        : clips( c )
        , mesh()
        , materials()
        , boneBoxes()
        , bindMatrices()
        , frameOffset( 0 )
        , waiting()
        , madeCount( 0 )
        , addedCount( 0 )
    {GUCEF_TRACE;

    }

    /** The float4 values of a frame */
    UInt32 GetFrameSize( void ) const {GUCEF_TRACE; return clips.GetBoneCount() * CCrowdClipBaker::ValuesPerBone / 4;}

    CCrowdClipBaker clips;
    Ogre::MeshPtr mesh;
    TMaterialVector materials;                      /**< one for each sub mesh */
    COgreNextCrowdMesh::TBoxVector boneBoxes;
    TMatrixVector bindMatrices;                     /**< from the space of a bone to that of the mesh in the bind pose */
    UInt32 frameOffset;                             /**< in the parameter buffer */
    GUCEF::vector< UInt32 > waiting;                /**< the places of the characters that are not used */
    UInt32 madeCount;                               /**< of all its characters */
    UInt32 addedCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 COgreNextCrowd::None;
const UInt32 COgreNextCrowd::PlaceBits;

/*-------------------------------------------------------------------------*/

COgreNextCrowd::CPlay::CPlay( void )
    : clip( 0 )
    , speed( 1.0f )
    , time( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextCrowd::CCharacter::CCharacter( void )
    : meshSet( 0 )
    , generation( 0 )
    , isUsed( false )
    , isVisible( true )
    , isDissolving( false )
    , isWaiting( false )
    , node( GUCEF_NULL )
    , item( GUCEF_NULL )
    , outline( GUCEF_NULL )
    , record( 0 )
    , now()
    , before()
    , next()
    , blendTime( 0.0f )
    , blendPast( 0.0f )
    , nextBlendTime( 0.0f )
    , data()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextCrowd::COgreNextCrowd( Ogre::SceneManager& sceneManager )
    : m_sceneManager( sceneManager )
    , m_hlms( COgreNextCrowdMaterial::THlms::Get( Ogre::Root::getSingleton().getHlmsManager() ) )
    , m_meshSets()
    , m_characters()
    , m_characterCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextCrowd::~COgreNextCrowd()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextCrowd::AddMeshSet( const CORE::CString& name, const TLevelVector& levels, const TDatablockVector& datablocks, const CCrowdClipBaker& clips, CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_hlms )
    {
        problem = "a crowd needs the PBS of GUCEF";
        return None;
    }
    static UInt32 counter = 0;
    const CORE::CString uniqueName = name + "/crowd" + CORE::ToString( ++counter );
    CMeshSet* set = GUCEF_NEW CMeshSet( clips );
    set->mesh = COgreNextCrowdMesh::Create( uniqueName, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME, levels, clips, set->boneBoxes, problem );
    bool isMade = !!set->mesh;

    Ogre::HlmsManager* hlmsManager = Ogre::Root::getSingleton().getHlmsManager();
    for ( unsigned s=0; isMade && s<set->mesh->getNumSubMeshes(); ++s )
    {
        const Ogre::HlmsDatablock* datablock = s < datablocks.size() ? datablocks[ s ] : GUCEF_NULL;
        if ( GUCEF_NULL == datablock )
            datablock = hlmsManager->getDatablock( set->mesh->getSubMesh( s )->getMaterialName() );
        isMade = GUCEF_NULL != datablock && datablock->getCreator() == m_hlms;
        if ( isMade )
            set->materials.push_back( GUCEF_NEW COgreNextCrowdMaterial( *m_hlms, *static_cast< const Ogre::HlmsPbsDatablock* >( datablock ), uniqueName + "/" + CORE::ToString( (UInt32) s ) ) );
        else
            problem = "the material of the sub mesh " + CORE::ToString( (UInt32) s ) + " is not one of the PBS of GUCEF";
    }
    if ( isMade )
    {
        const UInt32 size = clips.GetFrameCount() * set->GetFrameSize();
        set->frameOffset = m_hlms->GetParameterBuffer().Allocate( size );
        // a float has all offsets up to this one
        isMade = 0 != set->frameOffset && set->frameOffset < ( 1u << 24 ) && m_hlms->GetParameterBuffer().Write( set->frameOffset, clips.GetFrames(), size );
        if ( !isMade )
            problem = "the parameter buffer has no room for the frames of the clips";
    }
    for ( UInt32 b=0; b<clips.GetBoneCount(); ++b )
        set->bindMatrices.push_back( clips.GetSkeleton()->GetBone( b ).inverseBind.InverseAffine() );
    m_meshSets.push_back( set );
    if ( isMade )
        return (UInt32) m_meshSets.size();

    // the same way back as for the others
    DestroyMeshSet( *set );
    GUCEF_DELETE set;
    m_meshSets.pop_back();
    return None;
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::DestroyMeshSet( CMeshSet& set )
{GUCEF_TRACE;

    for ( size_t m=0; m<set.materials.size(); ++m )
        GUCEF_DELETE set.materials[ m ];
    set.materials.clear();
    if ( set.mesh )
        Ogre::MeshManager::getSingleton().remove( set.mesh );
    set.mesh.reset();
    if ( 0 != set.frameOffset )
        m_hlms->GetParameterBuffer().Free( set.frameOffset, set.clips.GetFrameCount() * set.GetFrameSize() );
    set.frameOffset = 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::Clear( void )
{GUCEF_TRACE;

    for ( size_t c=0; c<m_characters.size(); ++c )
    {
        CCharacter& character = m_characters[ c ];
        character.node->detachAllObjects();
        m_sceneManager.destroyItem( character.item );
        if ( GUCEF_NULL != character.outline )
            m_sceneManager.destroyItem( character.outline );
        m_sceneManager.destroySceneNode( character.node );
        m_hlms->GetObjectData().Release( character.record );
    }
    m_characters.clear();
    m_characterCount = 0;
    for ( size_t s=0; s<m_meshSets.size(); ++s )
    {
        DestroyMeshSet( *m_meshSets[ s ] );
        GUCEF_DELETE m_meshSets[ s ];
    }
    m_meshSets.clear();
}

/*-------------------------------------------------------------------------*/

const CCrowdClipBaker*
COgreNextCrowd::GetClips( UInt32 meshSet ) const
{GUCEF_TRACE;

    return None != meshSet && meshSet <= m_meshSets.size() ? &m_meshSets[ meshSet - 1 ]->clips : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::MeshPtr
COgreNextCrowd::GetMesh( UInt32 meshSet ) const
{GUCEF_TRACE;

    return None != meshSet && meshSet <= m_meshSets.size() ? m_meshSets[ meshSet - 1 ]->mesh : Ogre::MeshPtr();
}

/*-------------------------------------------------------------------------*/

COgreNextCrowd::CCharacter*
COgreNextCrowd::Find( UInt32 character )
{GUCEF_TRACE;

    return const_cast< CCharacter* >( static_cast< const COgreNextCrowd* >( this )->Find( character ) );
}

/*-------------------------------------------------------------------------*/

const COgreNextCrowd::CCharacter*
COgreNextCrowd::Find( UInt32 character ) const
{GUCEF_TRACE;

    // the place counts from 1, so that no character is None
    const UInt32 place = character & ( ( 1u << PlaceBits ) - 1 );
    if ( 0 == place || place > m_characters.size() )
        return GUCEF_NULL;
    const CCharacter& found = m_characters[ place - 1 ];
    return found.isUsed && found.generation == character >> PlaceBits ? &found : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
COgreNextCrowd::MakeItem( CCharacter& character, COgreNextCrowdMaterial::ELook look )
{GUCEF_TRACE;

    CMeshSet& set = *m_meshSets[ character.meshSet ];
    Ogre::Item* item = m_sceneManager.createItem( set.mesh, Ogre::SCENE_DYNAMIC );
    for ( size_t s=0; s<item->getNumSubItems(); ++s )
    {
        Ogre::SubItem* part = item->getSubItem( s );
        PLUGINGLUE::OGRENEXT::COgreNextObjectDataBuffer::Assign( *part, character.record );
        part->setDatablock( set.materials[ s ]->GetDatablock( look ) );
    }
    character.node->attachObject( item );
    return item;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCrowd::MakeCharacter( UInt32 meshSetIndex )
{GUCEF_TRACE;

    if ( m_characters.size() + 1 >= ( 1u << PlaceBits ) )
        return false;
    CMeshSet& set = *m_meshSets[ meshSetIndex ];
    CCharacter character;
    character.meshSet = meshSetIndex;
    COgreNextCrowdMaterial::SetFrames( character.data, set.frameOffset, set.GetFrameSize() );
    character.record = m_hlms->GetObjectData().Create( character.data );
    if ( 0 == character.record )
        return false;
    character.node = m_sceneManager.getRootSceneNode( Ogre::SCENE_DYNAMIC )->createChildSceneNode( Ogre::SCENE_DYNAMIC );
    character.item = MakeItem( character, COgreNextCrowdMaterial::LOOK_SOLID );
    character.item->setVisible( false );
    m_characters.push_back( character );
    // there is room for all of them, so that removing one does not allocate
    ++set.madeCount;
    if ( set.waiting.capacity() < set.madeCount )
        set.waiting.reserve( set.madeCount * 2 );
    set.waiting.push_back( (UInt32) m_characters.size() - 1 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCrowd::Reserve( UInt32 meshSet, UInt32 count )
{GUCEF_TRACE;

    if ( None == meshSet || meshSet > m_meshSets.size() )
        return false;
    CMeshSet& set = *m_meshSets[ meshSet - 1 ];
    const size_t missing = count > set.waiting.size() ? count - set.waiting.size() : 0;
    m_characters.reserve( m_characters.size() + missing );
    if ( set.waiting.capacity() < set.madeCount + missing )
        set.waiting.reserve( set.madeCount + missing );
    while ( set.waiting.size() < count )
        if ( !MakeCharacter( meshSet - 1 ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextCrowd::AddCharacter( UInt32 meshSet )
{GUCEF_TRACE;

    if ( None == meshSet || meshSet > m_meshSets.size() )
        return None;
    CMeshSet& set = *m_meshSets[ meshSet - 1 ];
    if ( set.waiting.empty() && !MakeCharacter( meshSet - 1 ) )
        return None;
    const UInt32 place = set.waiting.back();
    set.waiting.pop_back();
    ++m_characterCount;
    ++set.addedCount;

    CCharacter& character = m_characters[ place ];
    character.isUsed = true;
    character.isVisible = true;
    character.isWaiting = false;
    character.blendTime = 0.0f;
    character.data = COgreNextCrowdMaterial::TObjectData();
    COgreNextCrowdMaterial::SetFrames( character.data, set.frameOffset, set.GetFrameSize() );
    SetLook( character, COgreNextCrowdMaterial::LOOK_SOLID );
    character.node->setPosition( Ogre::Vector3::ZERO );
    character.node->setOrientation( Ogre::Quaternion::IDENTITY );
    character.node->setScale( Ogre::Vector3::UNIT_SCALE );
    character.now = CPlay();
    // no two characters of a set that follow each other start at the same part of a cycle
    if ( set.clips.GetClip( 0 ).IsLooped() )
        character.now.time = fmodf( (Float32) ( set.addedCount & 0xFFFF ) * 0.61803399f, 1.0f ) * set.clips.GetClip( 0 ).GetDuration();
    ShowItems( character );
    WritePose( character );
    return ( character.generation << PlaceBits ) | ( place + 1 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::RemoveCharacter( UInt32 character )
{GUCEF_TRACE;

    CCharacter* found = Find( character );
    if ( GUCEF_NULL == found )
        return;
    found->isUsed = false;
    found->generation = ( found->generation + 1 ) & ( ( 1u << ( 32 - PlaceBits ) ) - 1 );
    COgreNextCrowdMaterial::SetOutline( found->data, Ogre::ColourValue::Black, 0.0f );
    ShowItems( *found );
    m_meshSets[ found->meshSet ]->waiting.push_back( (UInt32) ( found - &m_characters[ 0 ] ) );
    --m_characterCount;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCrowd::IsCharacter( UInt32 character ) const
{GUCEF_TRACE;

    return GUCEF_NULL != Find( character );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextCrowd::GetCharacterCount( void ) const
{GUCEF_TRACE;

    return m_characterCount;
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::SetTransform( UInt32 character, const Ogre::Vector3& position, const Ogre::Quaternion& orientation, Float32 scale )
{GUCEF_TRACE;

    CCharacter* found = Find( character );
    if ( GUCEF_NULL == found )
        return;
    found->node->setPosition( position );
    found->node->setOrientation( orientation );
    found->node->setScale( scale, scale, scale );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::StartClip( CCharacter& character, UInt32 place, const CPlay& play, Float32 blendTime )
{GUCEF_TRACE;

    const CCrowdClipBaker& clips = m_meshSets[ character.meshSet ]->clips;
    const CCrowdClip& clip = clips.GetClip( play.clip );
    const CCrowdClip& clipBefore = clips.GetClip( character.now.clip );
    character.before = character.now;
    character.now = play;
    if ( clip.IsLooped() )
        character.now.time = clip.GetDuration() * ( clipBefore.IsLooped() ? clipBefore.GetClipTime( character.before.time ) / clipBefore.GetDuration() : fmodf( (Float32) ( place & 0xFFFF ) * 0.61803399f, 1.0f ) );
    character.blendTime = blendTime > 0.0f ? blendTime : 0.0f;
    character.blendPast = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCrowd::Play( UInt32 character, UInt32 clip, Float32 speed, Float32 blendTime )
{GUCEF_TRACE;

    CCharacter* found = Find( character );
    if ( GUCEF_NULL == found || clip >= m_meshSets[ found->meshSet ]->clips.GetClipCount() )
        return false;
    CPlay play;
    play.clip = clip;
    play.speed = speed;
    if ( clip == found->now.clip && m_meshSets[ found->meshSet ]->clips.GetClip( clip ).IsLooped() )
    {
        found->now.speed = speed;
        found->isWaiting = false;
        return true;
    }
    if ( found->blendTime > 0.0f && blendTime > 0.0f )
    {
        found->next = play;
        found->nextBlendTime = blendTime;
        found->isWaiting = true;
        return true;
    }
    found->isWaiting = false;
    StartClip( *found, (UInt32) ( found - &m_characters[ 0 ] ), play, blendTime );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextCrowd::GetClip( UInt32 character ) const
{GUCEF_TRACE;

    const CCharacter* found = Find( character );
    return GUCEF_NULL != found ? found->now.clip : 0;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextCrowd::GetClipTime( UInt32 character ) const
{GUCEF_TRACE;

    const CCharacter* found = Find( character );
    return GUCEF_NULL != found ? m_meshSets[ found->meshSet ]->clips.GetClip( found->now.clip ).GetClipTime( found->now.time ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::SetClipTime( UInt32 character, Float32 time )
{GUCEF_TRACE;

    CCharacter* found = Find( character );
    if ( GUCEF_NULL != found )
        found->now.time = m_meshSets[ found->meshSet ]->clips.GetClip( found->now.clip ).GetClipTime( time );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCrowd::IsClipFinished( UInt32 character ) const
{GUCEF_TRACE;

    const CCharacter* found = Find( character );
    if ( GUCEF_NULL == found )
        return false;
    const CCrowdClip& clip = m_meshSets[ found->meshSet ]->clips.GetClip( found->now.clip );
    return !clip.IsLooped() && found->now.time >= clip.GetDuration();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCrowd::IsBlending( UInt32 character ) const
{GUCEF_TRACE;

    const CCharacter* found = Find( character );
    return GUCEF_NULL != found && found->blendTime > 0.0f;
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::ShowItems( CCharacter& character )
{GUCEF_TRACE;

    const bool isShown = character.isUsed && character.isVisible && character.data.GetUserValue( 8 ) < 1.0f;
    character.item->setVisible( isShown );
    if ( GUCEF_NULL != character.outline )
        character.outline->setVisible( isShown && character.data.GetUserValue( 10 ) > 0.0f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::SetVisible( UInt32 character, bool isVisible )
{GUCEF_TRACE;

    CCharacter* found = Find( character );
    if ( GUCEF_NULL == found )
        return;
    found->isVisible = isVisible;
    ShowItems( *found );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::SetTint( UInt32 character, const Ogre::ColourValue& colour, Float32 strength )
{GUCEF_TRACE;

    CCharacter* found = Find( character );
    if ( GUCEF_NULL != found )
        COgreNextCrowdMaterial::SetTint( found->data, colour, strength );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::SetGlow( UInt32 character, const Ogre::ColourValue& colour, Float32 strength )
{GUCEF_TRACE;

    CCharacter* found = Find( character );
    if ( GUCEF_NULL != found )
        COgreNextCrowdMaterial::SetGlow( found->data, colour, strength );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::SetLook( CCharacter& character, COgreNextCrowdMaterial::ELook look )
{GUCEF_TRACE;

    const bool isDissolving = COgreNextCrowdMaterial::LOOK_DISSOLVING == look;
    if ( isDissolving == character.isDissolving )
        return;
    character.isDissolving = isDissolving;
    const CMeshSet& set = *m_meshSets[ character.meshSet ];
    for ( size_t s=0; s<character.item->getNumSubItems(); ++s )
        character.item->getSubItem( s )->setDatablock( set.materials[ s ]->GetDatablock( look ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::SetDissolve( UInt32 character, Float32 dissolve )
{GUCEF_TRACE;

    CCharacter* found = Find( character );
    if ( GUCEF_NULL == found )
        return;
    // the size of the spots follows that of the character
    const Float32 radius = m_meshSets[ found->meshSet ]->mesh->getBoundingSphereRadius();
    COgreNextCrowdMaterial::SetDissolve( found->data, dissolve, 12.0f / ( radius > 1.0e-6f ? radius : 1.0f ) );
    SetLook( *found, dissolve > 0.0f ? COgreNextCrowdMaterial::LOOK_DISSOLVING : COgreNextCrowdMaterial::LOOK_SOLID );
    ShowItems( *found );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::SetOutline( UInt32 character, const Ogre::ColourValue& colour, Float32 width )
{GUCEF_TRACE;

    CCharacter* found = Find( character );
    if ( GUCEF_NULL == found )
        return;
    COgreNextCrowdMaterial::SetOutline( found->data, colour, width );
    if ( GUCEF_NULL == found->outline && width > 0.0f )
    {
        found->outline = MakeItem( *found, COgreNextCrowdMaterial::LOOK_OUTLINE );
        found->outline->setCastShadows( false );
    }
    ShowItems( *found );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::SetUserValue( UInt32 character, UInt32 index, Float32 value )
{GUCEF_TRACE;

    CCharacter* found = Find( character );
    if ( GUCEF_NULL != found && index < 3 )
        found->data.SetUserValue( 13 + index, value );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::WritePose( CCharacter& character )
{GUCEF_TRACE;

    const CCrowdClipBaker& clips = m_meshSets[ character.meshSet ]->clips;
    const CCrowdClip& clip = clips.GetClip( character.now.clip );
    const Float32 frame = clip.GetFrame( clip.GetClipTime( character.now.time ) );
    Float32 frameBefore = 0.0f, weightBefore = 0.0f;
    if ( character.blendTime > 0.0f )
    {
        const CCrowdClip& clipBefore = clips.GetClip( character.before.clip );
        frameBefore = clipBefore.GetFrame( clipBefore.GetClipTime( character.before.time ) );
        const Float32 part = character.blendPast / character.blendTime;
        weightBefore = 1.0f - part * part * ( 3.0f - 2.0f * part );
    }
    COgreNextCrowdMaterial::SetPose( character.data, frame, frameBefore, weightBefore );
    m_hlms->GetObjectData().Update( character.record, character.data );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::Update( Float32 seconds )
{GUCEF_TRACE;

    for ( size_t c=0; c<m_characters.size(); ++c )
    {
        CCharacter& character = m_characters[ c ];
        if ( !character.isUsed )
            continue;
        const CCrowdClipBaker& clips = m_meshSets[ character.meshSet ]->clips;
        const CCrowdClip& clip = clips.GetClip( character.now.clip );
        character.now.time += seconds * character.now.speed;
        if ( clip.IsLooped() || character.now.time > clip.GetDuration() )
            character.now.time = clip.GetClipTime( character.now.time );
        if ( character.blendTime > 0.0f )
        {
            character.before.time = clips.GetClip( character.before.clip ).GetClipTime( character.before.time + seconds * character.before.speed );
            character.blendPast += seconds;
            if ( character.blendPast >= character.blendTime )
            {
                character.blendTime = 0.0f;
                if ( character.isWaiting )
                {
                    character.isWaiting = false;
                    StartClip( character, (UInt32) c, character.next, character.nextBlendTime );
                }
            }
        }
        WritePose( character );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowd::GetPosedMatrix( const CCharacter& character, UInt32 bone, Float32* rows ) const
{GUCEF_TRACE;

    const CCrowdClipBaker& clips = m_meshSets[ character.meshSet ]->clips;
    clips.GetMatrix( character.data.GetUserValue( 0 ), bone, rows );
    const Float32 weightBefore = character.data.GetUserValue( 2 );
    if ( weightBefore <= 0.0f )
        return;
    Float32 rowsBefore[ CCrowdClipBaker::ValuesPerBone ];
    clips.GetMatrix( character.data.GetUserValue( 1 ), bone, rowsBefore );
    for ( UInt32 v=0; v<CCrowdClipBaker::ValuesPerBone; ++v )
        rows[ v ] += ( rowsBefore[ v ] - rows[ v ] ) * weightBefore;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCrowd::GetBoneTransform( UInt32 character, UInt32 bone, MATH::TFloat32Transform3D& transform ) const
{GUCEF_TRACE;

    const CCharacter* found = Find( character );
    if ( GUCEF_NULL == found || bone >= m_meshSets[ found->meshSet ]->bindMatrices.size() )
        return false;
    Float32 rows[ 16 ] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f };
    GetPosedMatrix( *found, bone, rows );
    MATH::TFloat32Matrix4D matrix = MATH::TFloat32Matrix4D::FromRowMajor( rows ) * m_meshSets[ found->meshSet ]->bindMatrices[ bone ];

    // the mix of two poses can have skewed axes, which a transform cannot: the second and the third are turned to right angles and keep their lengths
    Ogre::Vector3 axes[ 3 ];
    Float32 lengths[ 3 ];
    for ( UInt32 a=0; a<3; ++a )
    {
        axes[ a ] = Ogre::Vector3( matrix( 0, a ), matrix( 1, a ), matrix( 2, a ) );
        lengths[ a ] = axes[ a ].normalise();
    }
    const bool isMirrored = axes[ 0 ].crossProduct( axes[ 1 ] ).dotProduct( axes[ 2 ] ) < 0.0f;
    axes[ 1 ] -= axes[ 0 ] * axes[ 0 ].dotProduct( axes[ 1 ] );
    axes[ 1 ].normalise();
    axes[ 2 ] = axes[ 0 ].crossProduct( axes[ 1 ] ) * ( isMirrored ? -1.0f : 1.0f );
    for ( UInt32 a=0; a<3; ++a )
        for ( UInt32 r=0; r<3; ++r )
            matrix( r, a ) = axes[ a ][ r ] * lengths[ a ];
    return MATH::TFloat32Transform3D::FromMatrix( matrix, transform );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextCrowd::Pick( const Ogre::Ray& ray, Float32& distance ) const
{GUCEF_TRACE;

    UInt32 nearest = None;
    const Ogre::Vector3& origin = ray.getOrigin();
    const Ogre::Vector3& direction = ray.getDirection();
    const Float32 squaredLength = direction.squaredLength();
    for ( size_t c=0; c<m_characters.size() && squaredLength > 0.0f; ++c )
    {
        const CCharacter& character = m_characters[ c ];
        if ( !character.isUsed || !character.item->getVisible() )
            continue;

        // most rays pass the sphere of all poses by
        const CMeshSet& set = *m_meshSets[ character.meshSet ];
        const Ogre::Vector3& position = character.node->getPosition();
        const Ogre::Quaternion& orientation = character.node->getOrientation();
        const Float32 scale = character.node->getScale().x;
        const Float32 radius = set.mesh->getAabb().getRadius() * scale;
        const Ogre::Vector3 toCentre = position + orientation * ( set.mesh->getAabb().mCenter * scale ) - origin;
        const Float32 along = toCentre.dotProduct( direction ) / squaredLength;
        if ( scale <= 0.0f || ( toCentre - direction * along ).squaredLength() > radius * radius )
            continue;
        const Float32 reach = radius / sqrtf( squaredLength );
        if ( along + reach < 0.0f || ( None != nearest && along - reach > distance ) )
            continue;

        // the ray in the space of the character and then in that of the bind pose of each bone: lengths along it stay the same
        const Ogre::Quaternion back = orientation.Inverse();
        const Ogre::Vector3 localOrigin = back * ( origin - position ) / scale;
        const Ogre::Vector3 localDirection = back * direction / scale;
        for ( UInt32 b=0; b<set.boneBoxes.size(); ++b )
        {
            const Ogre::Aabb& box = set.boneBoxes[ b ];
            if ( box.mHalfSize.x < 0.0f )
                continue;
            Float32 r[ CCrowdClipBaker::ValuesPerBone ];
            GetPosedMatrix( character, b, r );
            const Ogre::Matrix4 posed( r[ 0 ], r[ 1 ], r[ 2 ], r[ 3 ], r[ 4 ], r[ 5 ], r[ 6 ], r[ 7 ], r[ 8 ], r[ 9 ], r[ 10 ], r[ 11 ], 0.0f, 0.0f, 0.0f, 1.0f );
            const Ogre::Matrix4 toBind = posed.inverseAffine();
            const Ogre::Vector3 bindOrigin = toBind.transformAffine( localOrigin );
            const Ogre::Vector3 bindDirection = toBind.transformAffine( localOrigin + localDirection ) - bindOrigin;
            const Ogre::AxisAlignedBox bounds( box.getMinimum() - Ogre::Vector3( 1.0e-4f ), box.getMaximum() + Ogre::Vector3( 1.0e-4f ) );
            const std::pair< bool, Ogre::Real > hit = Ogre::Math::intersects( Ogre::Ray( bindOrigin, bindDirection ), bounds );
            if ( hit.first && ( None == nearest || (Float32) hit.second < distance ) )
            {
                nearest = ( character.generation << PlaceBits ) | ( (UInt32) c + 1 );
                distance = (Float32) hit.second;
            }
        }
    }
    return nearest;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreNextCrowd::GetSceneNode( UInt32 character ) const
{GUCEF_TRACE;

    const CCharacter* found = Find( character );
    return GUCEF_NULL != found ? found->node : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
COgreNextCrowd::GetItem( UInt32 character ) const
{GUCEF_TRACE;

    const CCharacter* found = Find( character );
    return GUCEF_NULL != found ? found->item : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextCrowd::GetMeshSet( UInt32 character ) const
{GUCEF_TRACE;

    const CCharacter* found = Find( character );
    return GUCEF_NULL != found ? found->meshSet + 1 : None;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
