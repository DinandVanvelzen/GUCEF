/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include <string.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefANIMATION_CAnimationJsonCodec.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CAnimationJsonCodec::DataStoreCodecType = "json";
const char* const CAnimationJsonCodec::SkeletonFileExtension = "gucskel.json";
const char* const CAnimationJsonCodec::ClipFileExtension = "gucanim.json";
const char* const CAnimationJsonCodec::RigProfileFileExtension = "rigprofile.json";
const char* const CAnimationJsonCodec::RigAliasFileExtension = "rigaliases.json";
const char* const CAnimationJsonCodec::RigSynonymFileExtension = "rigsynonyms.json";
const char* const CAnimationJsonCodec::TagVocabularyFileExtension = "tags.json";
const char* const CAnimationJsonCodec::RigMappingFileExtension = "rigmap.json";
const char* const CAnimationJsonCodec::BoneMaskFileExtension = "bonemask.json";
const char* const CAnimationJsonCodec::GraphFileExtension = "animgraph.json";
const char* const CAnimationJsonCodec::SocketSetFileExtension = "sockets.json";
const char* const CAnimationJsonCodec::IkRigFileExtension = "ikrig.json";
const char* const CAnimationJsonCodec::RetargeterFileExtension = "retargeter.json";
const char* const CAnimationJsonCodec::RigProgramFileExtension = "rigprogram.json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
SkipSpace( const char* text, UInt32 size, UInt32& position )
{GUCEF_TRACE;

    while ( position < size && ( ' ' == text[ position ] || '\t' == text[ position ] || '\r' == text[ position ] || '\n' == text[ position ] ) )
        ++position;
}

/*-------------------------------------------------------------------------*/

/** Consumes the token at the position when it is there */
static bool
Match( const char* text, UInt32 size, UInt32& position, const char* token, UInt32 tokenLength )
{GUCEF_TRACE;

    if ( size - position < tokenLength || 0 != memcmp( text + position, token, tokenLength ) )
        return false;
    position += tokenLength;
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
LookupDataStoreCodec( CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec )
{GUCEF_TRACE;

    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( CAnimationJsonCodec::DataStoreCodecType, codec, false ) &&
           !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

/** The first node of the tree, the given one included, that has the format member with this value */
static const CORE::CDataNode*
FindDocumentNode( const CORE::CDataNode& node, const CORE::CString& format )
{GUCEF_TRACE;

    if ( node.GetAttributeValueOrChildValueByName( "format" ).AsString( CORE::CString::Empty, true ) == format )
        return &node;
    CORE::CDataNode::const_iterator i = node.ConstBegin();
    while ( i != node.ConstEnd() )
    {
        const CORE::CDataNode* found = FindDocumentNode( *(*i), format );
        if ( GUCEF_NULL != found )
            return found;
        ++i;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

static bool
WriteDocument( const CORE::CIDataNodeSerializable& definition, const char* kind, const CORE::CString& id, CORE::CIOAccess& out )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupDataStoreCodec( codec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationJsonCodec: No data store codec for \"" << CAnimationJsonCodec::DataStoreCodecType << "\" is registered" );
        return false;
    }

    CORE::CDataNodeSerializableSettings settings;
    CORE::CDataNode document( kind, GUCEF_DATATYPE_OBJECT );
    if ( !definition.Serialize( document, settings ) || !codec->StoreDataTree( &document, &out ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationJsonCodec: Failed to write " << kind << " \"" << id << "\"" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
ReadDocument( CORE::CIOAccess& in, const char* kind, const char* format, CORE::CIDataNodeSerializable& definition )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupDataStoreCodec( codec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationJsonCodec: No data store codec for \"" << CAnimationJsonCodec::DataStoreCodecType << "\" is registered" );
        return false;
    }

    CORE::CDataNode tree;
    if ( !codec->BuildDataTree( &tree, &in ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationJsonCodec: The data of a " << kind << " is not valid JSON" );
        return false;
    }

    const CORE::CDataNode* document = FindDocumentNode( tree, CORE::CString( format ) );
    if ( GUCEF_NULL == document )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationJsonCodec: The data is not a " << kind << ", no member \"format\" with value \"" << format << "\"" );
        return false;
    }

    CORE::CDataNodeSerializableSettings settings;
    return definition.Deserialize( *document, settings );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationJsonCodec::CAnimationJsonCodec( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::IsAvailable( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    return LookupDataStoreCodec( codec );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::IsDocumentOfFormat( const void* data, UInt32 size, const char* format )
{GUCEF_TRACE;

    if ( GUCEF_NULL == data || GUCEF_NULL == format )
        return false;
    const char* text = static_cast< const char* >( data );
    UInt32 position = 0;
    if ( size >= 3 && 0 == memcmp( text, "\xEF\xBB\xBF", 3 ) )
        position = 3;
    SkipSpace( text, size, position );
    if ( position >= size || '{' != text[ position ] )
        return false;

    const UInt32 formatLength = static_cast< UInt32 >( strlen( format ) );
    for ( ; position<size; ++position )
    {
        UInt32 at = position;
        if ( !Match( text, size, at, "\"format\"", 8 ) )
            continue;
        SkipSpace( text, size, at );
        if ( !Match( text, size, at, ":", 1 ) )
            continue;
        SkipSpace( text, size, at );
        return Match( text, size, at, "\"", 1 ) && Match( text, size, at, format, formatLength ) && Match( text, size, at, "\"", 1 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::WriteSkeleton( const CSkeletonDefinition& skeleton, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return WriteDocument( skeleton, "skeleton", skeleton.GetId(), out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::ReadSkeleton( CORE::CIOAccess& in, CSkeletonDefinition& skeleton ) const
{GUCEF_TRACE;

    return ReadDocument( in, "skeleton", CSkeletonDefinition::FormatName, skeleton );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::WriteClip( const CAnimationClip& clip, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return WriteDocument( clip, "clip", clip.GetInfo().name, out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::ReadClip( CORE::CIOAccess& in, CAnimationClip& clip ) const
{GUCEF_TRACE;

    return ReadDocument( in, "clip", CAnimationClip::FormatName, clip );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::WriteRigProfile( const CRigProfile& profile, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return WriteDocument( profile, "rig profile", profile.id, out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::ReadRigProfile( CORE::CIOAccess& in, CRigProfile& profile ) const
{GUCEF_TRACE;

    return ReadDocument( in, "rig profile", CRigProfile::FormatName, profile );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::WriteRigAliasTable( const CRigAliasTable& table, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return WriteDocument( table, "alias table", table.id, out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::ReadRigAliasTable( CORE::CIOAccess& in, CRigAliasTable& table ) const
{GUCEF_TRACE;

    return ReadDocument( in, "alias table", CRigAliasTable::FormatName, table );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::WriteRigSynonymTable( const CRigSynonymTable& table, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return WriteDocument( table, "synonym table", table.id, out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::ReadRigSynonymTable( CORE::CIOAccess& in, CRigSynonymTable& table ) const
{GUCEF_TRACE;

    return ReadDocument( in, "synonym table", CRigSynonymTable::FormatName, table );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::WriteTagVocabulary( const CAnimationTagVocabulary& vocabulary, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return WriteDocument( vocabulary, "tag vocabulary", vocabulary.GetProfileId(), out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::ReadTagVocabulary( CORE::CIOAccess& in, CAnimationTagVocabulary& vocabulary ) const
{GUCEF_TRACE;

    return ReadDocument( in, "tag vocabulary", CAnimationTagVocabulary::FormatName, vocabulary );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::WriteRigMapping( const CRigMapping& mapping, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return WriteDocument( mapping, "rig mapping", mapping.skeletonPath, out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::ReadRigMapping( CORE::CIOAccess& in, CRigMapping& mapping ) const
{GUCEF_TRACE;

    return ReadDocument( in, "rig mapping", CRigMapping::FormatName, mapping );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::WriteBoneMask( const CBoneMaskDefinition& mask, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return WriteDocument( mask, "bone mask", mask.id, out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::ReadBoneMask( CORE::CIOAccess& in, CBoneMaskDefinition& mask ) const
{GUCEF_TRACE;

    return ReadDocument( in, "bone mask", CBoneMaskDefinition::FormatName, mask );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::WriteSocketSet( const CSocketSet& sockets, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return WriteDocument( sockets, "socket set", sockets.id, out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::ReadSocketSet( CORE::CIOAccess& in, CSocketSet& sockets ) const
{GUCEF_TRACE;

    return ReadDocument( in, "socket set", CSocketSet::FormatName, sockets );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::WriteIkRig( const CIkRigDefinition& rig, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return WriteDocument( rig, "IK rig", rig.retargetRoot, out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::ReadIkRig( CORE::CIOAccess& in, CIkRigDefinition& rig ) const
{GUCEF_TRACE;

    return ReadDocument( in, "IK rig", CIkRigDefinition::FormatName, rig );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::WriteRetargeter( const CRetargeterDefinition& retargeter, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return WriteDocument( retargeter, "retargeter", retargeter.sourceIkRig, out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::ReadRetargeter( CORE::CIOAccess& in, CRetargeterDefinition& retargeter ) const
{GUCEF_TRACE;

    return ReadDocument( in, "retargeter", CRetargeterDefinition::FormatName, retargeter );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::WriteRigProgram( const CRigProgramDefinition& program, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return WriteDocument( program, "rig program", program.units, out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::ReadRigProgram( CORE::CIOAccess& in, CRigProgramDefinition& program ) const
{GUCEF_TRACE;

    return ReadDocument( in, "rig program", CRigProgramDefinition::FormatName, program );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::WriteGraph( const CAnimationGraphDefinition& graph, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return WriteDocument( graph, "animation graph", graph.GetRootId(), out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationJsonCodec::ReadGraph( CORE::CIOAccess& in, CAnimationGraphDefinition& graph, CORE::CString* problem ) const
{GUCEF_TRACE;

    CORE::CString reason;
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDataNode tree;
    const CORE::CDataNode* document = GUCEF_NULL;
    if ( !LookupDataStoreCodec( codec ) )
        reason = "no data store codec for \"" + CORE::CString( DataStoreCodecType ) + "\" is registered";
    else
    if ( !codec->BuildDataTree( &tree, &in ) )
        reason = "the data is not valid JSON";
    else
    if ( GUCEF_NULL == ( document = FindDocumentNode( tree, CORE::CString( CAnimationGraphDefinition::FormatName ) ) ) )
        reason = "the data is not an animation graph, no member \"format\" with value \"" + CORE::CString( CAnimationGraphDefinition::FormatName ) + "\"";
    else
    if ( graph.Read( *document, reason ) )
        return true;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationJsonCodec: Cannot read the animation graph: " << reason );
    if ( GUCEF_NULL != problem )
        *problem = reason;
    return false;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
