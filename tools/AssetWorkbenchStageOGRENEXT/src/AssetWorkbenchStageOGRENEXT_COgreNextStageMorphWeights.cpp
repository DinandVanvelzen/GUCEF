/*
 *  AssetWorkbenchStageOGRENEXT: the morph weights of the cook target "ogrenext"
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

#include <OgreAnimation.h>
#include <OgreAnimationTrack.h>
#include <OgreItem.h>
#include <OgreKeyFrame.h>
#include <OgreMesh.h>
#include <OgreMesh2.h>
#include <OgrePose.h>
#include <OgreResourceGroupManager.h>
#include <OgreSubMesh2.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "pluginglueOGRENEXT_COgreNextSceneExtras.h"

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMODEL_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageModel.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMODEL_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMODEL_H ? */

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageMorphWeights.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const DocumentEnding = ".scene.gucef.json";

Int32
FindName( const CORE::CString::StringVector& names, const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t n=0; n<names.size(); ++n )
        if ( names[ n ] == name )
            return (Int32) n;
    return -1;
}

/** The names of the poses of a sub mesh, which OgreNext gives the index of for a name and does not list */
class CMeshPoseNames : public Ogre::SubMesh
{
    public:

    static void Get( const Ogre::Item& item, CORE::CString::StringVector& names )
    {GUCEF_TRACE;

        typedef std::map< Ogre::String, size_t > TPoseIndexMap;     // the type of the member of OgreNext

        for ( size_t s=0; s<item.getNumSubItems(); ++s )
        {
            const Ogre::SubMesh* subMesh = item.getSubItem( s )->getSubMesh();
            const TPoseIndexMap& poses = subMesh->*( &CMeshPoseNames::mPoseIndexMap );
            for ( size_t p=0; p<poses.size(); ++p )
                for ( TPoseIndexMap::const_iterator i = poses.begin(); i != poses.end(); ++i )
                    if ( (*i).second == p && FindName( names, (*i).first ) < 0 )
                        names.push_back( (*i).first );
        }
    }

    private:

    CMeshPoseNames( void );                 /**< not implemented: only the access to the member is used */
};

/** The targets of a description, at rest without a weight */
void
AddTargets( const CORE::CString::StringVector& poseNames, CORE::CDataNode& morph )
{GUCEF_TRACE;

    CORE::CDataNode* targets = morph.AddChild( "targets", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* weights = morph.AddChild( "weights", GUCEF_DATATYPE_ARRAY );
    for ( size_t p=0; p<poseNames.size(); ++p )
    {
        targets->AddValueAsChild( CORE::CVariant( poseNames[ p ] ) );
        weights->AddValueAsChild( CORE::CVariant( 0.0f ) );
    }
}

/** Adds what a key of a pose track gives the poses to the weights */
void
AddPoseInfluences( const Ogre::v1::VertexPoseKeyFrame& key, Float32 part, const Ogre::v1::PoseList& poses, const CORE::CString::StringVector& poseNames, GUCEF::vector< Float32 >& weights )
{GUCEF_TRACE;

    const Ogre::v1::VertexPoseKeyFrame::PoseRefList& references = key.getPoseReferences();
    for ( size_t r=0; r<references.size(); ++r )
    {
        if ( references[ r ].poseIndex >= poses.size() )
            continue;
        const Int32 target = FindName( poseNames, poses[ references[ r ].poseIndex ]->getName() );
        if ( target >= 0 )
            weights[ target ] += references[ r ].influence * part;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStageMorphWeights::COgreNextStageMorphWeights( COgreNextStageModel& model )
    : CIStageMorphWeights()
    , m_model( model )
    , m_player()
    , m_clipNames()
    , m_clipLengths()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageMorphWeights::~COgreNextStageMorphWeights()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMorphWeights::Attach( void )
{GUCEF_TRACE;

    Detach();
    Ogre::Item* item = m_model.GetItem();
    if ( GUCEF_NULL == item )
        return false;
    CORE::CString::StringVector poseNames;
    CMeshPoseNames::Get( *item, poseNames );
    if ( poseNames.empty() )
        return false;

    CORE::CDataNode morph( "morph", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL != m_model.GetBuiltMorph() )
        morph = *m_model.GetBuiltMorph();
    else
    if ( !ReadMeshAnimations( poseNames, morph ) && !ReadCookedDescription( poseNames, morph ) )
        AddTargets( poseNames, morph );

    CORE::CString problem;
    if ( !m_player.Attach( *item, morph, problem ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageMorphWeights: The morph targets of " << item->getMesh()->getName() << " cannot be shown: " << problem );
        return false;
    }
    m_player.GetClipNames( m_clipNames );
    m_clipLengths.assign( m_clipNames.size(), 0 );
    const CORE::CDataNode* animations = morph.FindChild( "animations" );
    for ( const CORE::CDataNode* animation = GUCEF_NULL != animations ? animations->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != animation; animation = animation->GetNext() )
        for ( size_t c=0; c<m_clipNames.size(); ++c )
            if ( m_clipNames[ c ] == animation->GetAttributeValueOrChildValueByName( "name" ).AsString() )
                m_clipLengths[ c ] = (UInt32) ( animation->GetAttributeValueOrChildValueByName( "length" ).AsFloat32() * 1000.0f + 0.5f );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMorphWeights::ReadMeshAnimations( const CORE::CString::StringVector& poseNames, CORE::CDataNode& morph ) const
{GUCEF_TRACE;

    const Ogre::v1::MeshPtr& mesh = m_model.GetMeshV1();
    if ( !mesh || 0 == mesh->getNumAnimations() )
        return false;
    const Ogre::v1::PoseList& poses = mesh->getPoseList();
    CORE::CDataNode animations( "animations", GUCEF_DATATYPE_ARRAY );
    GUCEF::vector< Float32 > weights( poseNames.size(), 0.0f );
    GUCEF::vector< Float32 > trackWeights( poseNames.size(), 0.0f );
    for ( unsigned short a=0; a<mesh->getNumAnimations(); ++a )
    {
        const Ogre::v1::Animation* source = mesh->getAnimation( a );
        // the times of the keys of every track, each once
        GUCEF::set< Float32 > times;
        const Ogre::v1::Animation::VertexTrackList& tracks = source->_getVertexTrackList();
        for ( Ogre::v1::Animation::VertexTrackList::const_iterator t = tracks.begin(); t != tracks.end(); ++t )
            if ( Ogre::v1::VAT_POSE == (*t).second->getAnimationType() )
                for ( size_t k=0; k<(*t).second->getNumKeyFrames(); ++k )
                    times.insert( (*t).second->getKeyFrame( k )->getTime() );
        if ( times.empty() )
            continue;
        CORE::CDataNode* animation = animations.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        animation->SetAttribute( "name", CORE::CString( source->getName() ) );
        animation->SetAttribute( "length", (Float32) source->getLength() );
        animation->SetAttribute( "loop", false );
        CORE::CDataNode* keys = animation->AddChild( "keys", GUCEF_DATATYPE_ARRAY );
        for ( GUCEF::set< Float32 >::const_iterator time = times.begin(); time != times.end(); ++time )
        {
            weights.assign( poseNames.size(), 0.0f );
            for ( Ogre::v1::Animation::VertexTrackList::const_iterator t = tracks.begin(); t != tracks.end(); ++t )
            {
                if ( Ogre::v1::VAT_POSE != (*t).second->getAnimationType() || 0 == (*t).second->getNumKeyFrames() )
                    continue;
                trackWeights.assign( poseNames.size(), 0.0f );
                Ogre::v1::KeyFrame* from = GUCEF_NULL;
                Ogre::v1::KeyFrame* to = GUCEF_NULL;
                const Float32 part = (Float32) (*t).second->getKeyFramesAtTime( Ogre::v1::TimeIndex( *time ), &from, &to );
                AddPoseInfluences( *static_cast< Ogre::v1::VertexPoseKeyFrame* >( from ), 1.0f - part, poses, poseNames, trackWeights );
                AddPoseInfluences( *static_cast< Ogre::v1::VertexPoseKeyFrame* >( to ), part, poses, poseNames, trackWeights );
                // every sub mesh has a track, and poses of one name in several of them have one weight
                for ( size_t w=0; w<weights.size(); ++w )
                    if ( 0.0f != trackWeights[ w ] )
                        weights[ w ] = trackWeights[ w ];
            }
            CORE::CDataNode* key = keys->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            key->SetAttribute( "time", *time );
            CORE::CDataNode* values = key->AddChild( "weights", GUCEF_DATATYPE_ARRAY );
            for ( size_t w=0; w<weights.size(); ++w )
                values->AddValueAsChild( CORE::CVariant( weights[ w ] ) );
        }
    }
    if ( !animations.HasChildren() )
        return false;
    AddTargets( poseNames, morph );
    morph.AddChild( animations );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMorphWeights::ReadCookedDescription( const CORE::CString::StringVector& poseNames, CORE::CDataNode& morph ) const
{GUCEF_TRACE;

    Ogre::Item* item = m_model.GetItem();
    if ( GUCEF_NULL == item )
        return false;
    const CORE::CString group( item->getMesh()->getGroup() );
    const CORE::CString meshName( item->getMesh()->getName() );
    CORE::CString folder = ASSETCONVERTER::CVfsPaths::FolderOf( meshName );
    bool found = false;
    try
    {
        while ( !found )
        {
            const CORE::CString pattern = folder.IsNULLOrEmpty() ? CORE::CString( "*" ) + DocumentEnding : folder + "/*" + DocumentEnding;
            Ogre::StringVectorPtr documents = Ogre::ResourceGroupManager::getSingleton().findResourceNames( group.STL_String(), pattern.STL_String() );
            size_t mostPoses = 0;
            for ( size_t d=0; documents && d<documents->size(); ++d )
            {
                CORE::CDataNode document;
                CORE::CString problem;
                CORE::CString::StringVector meshes;
                if ( !PLUGINGLUE::OGRENEXT::COgreNextSceneExtras::ReadDocument( (*documents)[ d ], group, document, problem ) )
                {
                    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageMorphWeights: " << problem );
                    continue;
                }
                document.GetValuesOfChildByName( "v1Meshes", meshes );
                bool named = false;
                for ( size_t m=0; m<meshes.size() && !named; ++m )
                    named = meshes[ m ] == meshName || meshName.EndsWith( "/" + meshes[ m ] ) || meshes[ m ].EndsWith( "/" + meshName );
                const CORE::CDataNode* nodes = named ? document.FindChild( "nodes" ) : GUCEF_NULL;
                for ( const CORE::CDataNode* node = GUCEF_NULL != nodes ? nodes->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != node; node = node->GetNext() )
                {
                    const CORE::CDataNode* description = node->FindChild( "morph" );
                    if ( GUCEF_NULL == description )
                        continue;
                    CORE::CString::StringVector targets;
                    description->GetValuesOfChildByName( "targets", targets );
                    size_t poses = 0;
                    for ( size_t t=0; t<targets.size(); ++t )
                        if ( FindName( poseNames, targets[ t ] ) >= 0 )
                            ++poses;
                    if ( poses <= mostPoses )
                        continue;
                    mostPoses = poses;
                    morph = *description;
                    // the name of a clip has the name of the node behind it, which the copy does not know
                    const CORE::CString ending = "/" + node->GetName();
                    CORE::CDataNode* animations = morph.FindChild( "animations" );
                    for ( CORE::CDataNode* animation = GUCEF_NULL != animations ? animations->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != animation; animation = animation->GetNext() )
                    {
                        const CORE::CString name = animation->GetAttributeValueOrChildValueByName( "name" ).AsString();
                        if ( name.Length() > ending.Length() && name.EndsWith( ending ) )
                            animation->SetAttribute( "name", name.SubstrFromRange( 0, name.Length() - ending.Length() ) );
                    }
                    found = true;
                }
            }
            if ( folder.IsNULLOrEmpty() )
                break;
            folder = ASSETCONVERTER::CVfsPaths::FolderOf( folder );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageMorphWeights: The clips of the morph targets of " << meshName << " cannot be looked up: " << e.getDescription() );
    }
    return found;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageMorphWeights::Detach( void )
{GUCEF_TRACE;

    m_player.Detach();
    m_clipNames.clear();
    m_clipLengths.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMorphWeights::IsAttached( void ) const
{GUCEF_TRACE;

    return m_player.IsAttached();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageMorphWeights::GetWeightCount( void ) const
{GUCEF_TRACE;

    return m_player.GetWeightCount();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextStageMorphWeights::GetWeightName( UInt32 index ) const
{GUCEF_TRACE;

    return m_player.GetWeightName( index );
}

/*-------------------------------------------------------------------------*/

Int32
COgreNextStageMorphWeights::FindWeight( const CORE::CString& name ) const
{GUCEF_TRACE;

    return m_player.FindWeight( name );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMorphWeights::SetWeight( UInt32 index, Float32 weight )
{GUCEF_TRACE;

    return m_player.SetWeight( index, weight );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextStageMorphWeights::GetWeight( UInt32 index ) const
{GUCEF_TRACE;

    return m_player.GetWeight( index );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMorphWeights::SampleMeshAnimation( const CORE::CString& clipName, Float32 time )
{GUCEF_TRACE;

    return m_player.SampleClip( clipName, time );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageMorphWeights::Apply( void )
{GUCEF_TRACE;

    // a pose weight of a sub item is shown by the next frame: nothing is held back
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageMorphWeights::GetPoseAnimations( CORE::CString::StringVector& names, GUCEF::vector< UInt32 >& lengthsInMs ) const
{GUCEF_TRACE;

    names = m_clipNames;
    lengthsInMs = m_clipLengths;
}

/*-------------------------------------------------------------------------*/

const ANIMPLUGINOGRENEXT::COgreNextPoseWeightPlayer&
COgreNextStageMorphWeights::GetPlayer( void ) const
{GUCEF_TRACE;

    return m_player;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
