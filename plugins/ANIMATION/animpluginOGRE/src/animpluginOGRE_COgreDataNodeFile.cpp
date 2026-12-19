/*
 *  animpluginOGRE: reads a cooked data node document file (<name>.<kind>.<codec>) from memory or from an Ogre resource group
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

#include "animpluginOGRE_COgreDataNodeFile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
COgreDataNodeFile::Parse( const void* data, UInt32 size, const CORE::CString& name, const CORE::CString& kind, CORE::CDataNode& document, CORE::CString& problem )
{GUCEF_TRACE;

    // the file is "<name>.<kind>.<codec>": the codec is the last extension, the data store codec of that name reads the bytes
    const CORE::CString fileName = name.SubstrFromRange( (UInt32) ( name.HasChar( '/', false ) + 1 ), name.Length() );
    const Int32 dot = fileName.HasChar( '.', false );
    const CORE::CString codecName = ( dot < 0 || dot+1 >= (Int32) fileName.Length() ) ? CORE::CString::Empty : fileName.SubstrFromRange( (UInt32) dot+1, fileName.Length() ).Lowercase();
    if ( codecName.IsNULLOrEmpty() )
    {
        problem = "the " + kind + " file \"" + name + "\" has no codec: the name must be \"<name>." + kind + ".<codec>\" with the name of a data store codec as last extension";
        return false;
    }
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) || codec.IsNULL() )
    {
        problem = "the " + kind + " file \"" + name + "\" has the codec \"" + codecName + "\" as last extension, which is not a registered data store codec: the name must be \"<name>." +
                  kind + ".<codec>\"";
        return false;
    }
    if ( !fileName.Lowercase().EndsWith( CORE::CString( "." ) + kind + "." + codecName ) )
    {
        problem = "the " + kind + " file \"" + name + "\" is not of the kind \"" + kind + "\": the name must be \"<name>." + kind + "." + codecName + "\"";
        return false;
    }

    CORE::CDynamicBuffer bytes;
    bytes.LinkTo( data, size );
    CORE::CDynamicBufferAccess access( bytes );
    CORE::CDataNode loaded;
    if ( !codec->BuildDataTree( &loaded, &access ) )
    {
        problem = "the " + kind + " file \"" + name + "\" cannot be read with the codec \"" + codecName + "\"";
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
    document = *top;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreDataNodeFile::Load( const Ogre::String& resourceName, const Ogre::String& group, const CORE::CString& kind, CORE::CDataNode& document, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString resource( resourceName.c_str() );
    try
    {
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( resourceName, group );
        if ( !stream )
        {
            problem = "the " + kind + " resource \"" + resource + "\" cannot be opened";
            return false;
        }
        const size_t size = stream->size();
        if ( size > 0xFFFFFFFFu )
        {
            problem = "the " + kind + " resource \"" + resource + "\" is larger than 4 GiB";
            return false;
        }
        GUCEF::vector< UInt8 > bytes( size );
        if ( size > 0 && stream->read( &bytes[ 0 ], size ) != size )
        {
            problem = "the " + kind + " resource \"" + resource + "\" cannot be read to its end";
            return false;
        }
        return Parse( bytes.empty() ? GUCEF_NULL : &bytes[ 0 ], (UInt32) size, resource, kind, document, problem );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the " + kind + " resource \"" + resource + "\" cannot be opened: " + e.getDescription().c_str();
        return false;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
