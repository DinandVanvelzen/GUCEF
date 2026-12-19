/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H
#include "pluginglueOGRECOMMON_CIOAccessToOgreDataStream.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#include "animpluginOGRE_COgreSkeletonImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */

#include "animpluginOGRE_COgreSkeletonCodec.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The id of the header chunk of Ogre's serializers */
const UInt16 HeaderChunkId = 0x1000;

/** The version string of the skeleton serializer starts with this, after the header chunk id */
const char* const SkeletonVersionPrefix = "[Serializer_v1.";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const COgreSkeletonCodec::TypeName = GUCEF_ANIMPLUGINOGRE_SKELETON_CODEC_TYPE_NAME;
const char* const COgreSkeletonCodec::FileExtension = "skeleton";

/*-------------------------------------------------------------------------*/

COgreSkeletonCodec::COgreSkeletonCodec( void )
    : ANIMATION::CIAnimationCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreSkeletonCodec::~COgreSkeletonCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreSkeletonCodec::GetType( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

bool
COgreSkeletonCodec::CanHandle( ANIMATION::TAnimationDefinitionKind kind ) const
{GUCEF_TRACE;

    return ANIMATION::ANIMATIONDEFINITIONKIND_SKELETON == kind;
}

/*-------------------------------------------------------------------------*/

bool
COgreSkeletonCodec::CanRead( const void* header, UInt32 headerSize ) const
{GUCEF_TRACE;

    const UInt32 prefixLength = (UInt32) strlen( SkeletonVersionPrefix );
    if ( GUCEF_NULL == header || headerSize < 2 + prefixLength )
        return false;
    const UInt8* bytes = static_cast< const UInt8* >( header );
    const bool littleEndian = ( HeaderChunkId & 0xFF ) == bytes[ 0 ] && ( HeaderChunkId >> 8 ) == bytes[ 1 ];
    const bool bigEndian = ( HeaderChunkId >> 8 ) == bytes[ 0 ] && ( HeaderChunkId & 0xFF ) == bytes[ 1 ];
    if ( !littleEndian && !bigEndian )
        return false;
    return 0 == memcmp( bytes + 2, SkeletonVersionPrefix, prefixLength );
}

/*-------------------------------------------------------------------------*/

bool
COgreSkeletonCodec::ReadSkeleton( CORE::CIOAccess& in, ANIMATION::CSkeletonDefinition& skeleton ) const
{GUCEF_TRACE;

    OgreV1Names::TOgreV1SkeletonManager* manager = OgreV1Names::TOgreV1SkeletonManager::getSingletonPtr();
    if ( GUCEF_NULL == manager )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreSkeletonCodec: there is no Ogre::Root, so no skeleton manager to read a skeleton with" );
        return false;
    }

    // a skeleton of its own per read: the address of the output is unique among the reads that run at the same time
    const Ogre::String name = ( CORE::CString( GUCEF_ANIMPLUGINOGRE_LINE_PLUGIN_NAME ) + "/OgreSkeletonCodec/" + CORE::ToString( (UInt64) (size_t) &skeleton ) ).STL_String();
    OgreV1Names::TOgreV1SkeletonPtr ogreSkeleton;
    bool success = false;
    try
    {
        ogreSkeleton = manager->create( name, PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::GetOgreV1InternalResourceGroupName(), true );
        Ogre::DataStreamPtr stream( OGRE_NEW PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::CIOAccessToOgreDataStream( in, name, true ) );
        OgreV1Names::TOgreV1SkeletonSerializer serializer;
        serializer.importSkeleton( stream, ogreSkeleton.get() );

        CORE::CString error;
        ANIMATION::CSkeletonDefinition definition;
        success = COgreSkeletonImporter::Import( *ogreSkeleton, definition, GUCEF_NULL, &error );
        if ( success )
            skeleton = definition;
        else
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreSkeletonCodec: " << error );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreSkeletonCodec: Ogre cannot read the skeleton: " << e.getDescription() );
        success = false;
    }
    if ( ogreSkeleton )
    {
        manager->remove( ogreSkeleton );
        ogreSkeleton.reset();
    }
    return success;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
