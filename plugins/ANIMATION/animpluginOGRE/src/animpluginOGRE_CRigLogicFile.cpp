/*
 *  animpluginOGRE: loads a cooked rig logic file (.guprig.<codec>) and binds it to the rig logic pose modifier of an entity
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


#include "OgreResourceGroupManager.h"
#include "OgreDataStream.h"

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "animpluginOGRE_CRigLogicFile.h"

namespace GUCEF {
namespace ANIMPLUGINOGRE {

bool
CRigLogicFile::Parse( const void* data, UInt32 size, const CORE::CString& name, ANIMATION::CRigLogicDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    // the file is "<name>.guprig.<codec>": the codec is the last extension, the data store codec of that name reads the bytes
    const CORE::CString fileName = name.SubstrFromRange( (UInt32) ( name.HasChar( '/', false ) + 1 ), name.Length() );
    const Int32 dot = fileName.HasChar( '.', false );
    const CORE::CString codecName = ( dot < 0 || dot+1 >= (Int32) fileName.Length() ) ? CORE::CString::Empty : fileName.SubstrFromRange( (UInt32) dot+1, fileName.Length() ).Lowercase();
    if ( codecName.IsNULLOrEmpty() )
    {
        problem = "the rig logic file \"" + name + "\" has no codec: the name must be \"<name>." + ANIMATION::CRigLogicDefinition::FileExtension + ".<codec>\" with the name of a data store codec as last extension";
        return false;
    }
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) || codec.IsNULL() )
    {
        problem = "the rig logic file \"" + name + "\" has the codec \"" + codecName + "\" as last extension, which is not a registered data store codec: the name must be \"<name>." +
                  ANIMATION::CRigLogicDefinition::FileExtension + ".<codec>\"";
        return false;
    }
    if ( !fileName.Lowercase().EndsWith( CORE::CString( "." ) + ANIMATION::CRigLogicDefinition::FileExtension + "." + codecName ) )
    {
        problem = "the rig logic file \"" + name + "\" is not of the kind \"" + ANIMATION::CRigLogicDefinition::FileExtension + "\": the name must be \"<name>." +
                  ANIMATION::CRigLogicDefinition::FileExtension + "." + codecName + "\"";
        return false;
    }

    CORE::CDynamicBuffer bytes;
    bytes.LinkTo( data, size );
    CORE::CDynamicBufferAccess access( bytes );
    CORE::CDataNode loaded;
    if ( !codec->BuildDataTree( &loaded, &access ) )
    {
        problem = "the rig logic file \"" + name + "\" cannot be read with the codec \"" + codecName + "\"";
        return false;
    }

    // the codecs give the top object as the node itself or as its only child
    const CORE::CDataNode* top = &loaded;
    if ( 0 == loaded.GetAttCount() && 1 == loaded.GetNrOfDirectChildNodes() )
    {
        const CORE::CDataNode* child = loaded.GetFirstChild();
        if ( GUCEF_NULL != child && child->GetName().IsNULLOrEmpty() && ( GUCEF_DATATYPE_OBJECT == child->GetNodeType() || GUCEF_DATATYPE_ARRAY == child->GetNodeType() ) )
            top = child;
    }

    ANIMATION::CRigLogicDefinition loadedDefinition;
    if ( !loadedDefinition.Deserialize( *top, problem ) )
    {
        problem = "the rig logic file \"" + name + "\" cannot be read: " + problem;
        return false;
    }
    definition = loadedDefinition;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicFile::Load( const Ogre::String& resourceName, const Ogre::String& group, ANIMATION::CRigLogicDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    try
    {
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( resourceName, group );
        if ( !stream )
        {
            problem = "the rig logic resource \"" + CORE::CString( resourceName.c_str() ) + "\" cannot be opened";
            return false;
        }
        const size_t size = stream->size();
        if ( size > 0xFFFFFFFFu )
        {
            problem = "the rig logic resource \"" + CORE::CString( resourceName.c_str() ) + "\" is larger than 4 GiB";
            return false;
        }
        GUCEF::vector< UInt8 > bytes( size );
        if ( size > 0 && stream->read( &bytes[ 0 ], size ) != size )
        {
            problem = "the rig logic resource \"" + CORE::CString( resourceName.c_str() ) + "\" cannot be read to its end";
            return false;
        }
        return Parse( bytes.empty() ? GUCEF_NULL : &bytes[ 0 ], (UInt32) size, CORE::CString( resourceName.c_str() ), definition, problem );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the rig logic resource \"" + CORE::CString( resourceName.c_str() ) + "\" cannot be opened: " + e.getDescription().c_str();
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicFile::LoadInto( const Ogre::String& resourceName, const Ogre::String& group, ANIMATION::CRigLogicPoseModifier& modifier, CORE::CString& problem )
{GUCEF_TRACE;

    ANIMATION::CRigLogicDefinition definition;
    return Load( resourceName, group, definition, problem ) && modifier.SetDefinition( definition, problem );
}

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */
