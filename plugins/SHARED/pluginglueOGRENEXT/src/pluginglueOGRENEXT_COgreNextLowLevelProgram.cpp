/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include "OgreHighLevelGpuProgram.h"
#include "OgreHighLevelGpuProgramManager.h"
#include "OgreResourceGroupManager.h"

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "pluginglueOGRENEXT_COgreNextLowLevelProgram.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const DataModuleName = "pluginglueOGRENEXT";

/** The language that the render system in use takes; NULL for none of the three */
const char*
FindShadingLanguage( void )
{GUCEF_TRACE;

    static const char* const languages[ 3 ] = { "glslvk", "hlsl", "glsl" };
    for ( UInt32 i=0; i<3; ++i )
        if ( Ogre::HighLevelGpuProgramManager::getSingleton().isLanguageSupported( languages[ i ] ) )
            return languages[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const UInt32 MaxIncludeDepth = 8;

/*-------------------------------------------------------------------------*/

bool
LoadShaderSource( const CORE::CString& fileName, Ogre::String& source, CORE::CString& problem, UInt32 depth = 0 )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = CORE::CString( DataModuleName ) + "/shaders/" + fileName;
    CORE::CDynamicBuffer buffer;
    if ( !vfs.MountModuleData( DataModuleName ) || !vfs.LoadFile( buffer, path ) || 0 == buffer.GetDataSize() )
    {
        problem = "the shader file " + path + " cannot be read";
        return false;
    }
    source.assign( static_cast< const char* >( buffer.GetConstBufferPtr() ), buffer.GetDataSize() );

    static const char Directive[] = "#include \"";
    Ogre::String::size_type place = source.find( Directive );
    while ( Ogre::String::npos != place )
    {
        const Ogre::String::size_type begin = place + sizeof( Directive ) - 1;
        const Ogre::String::size_type end = source.find( '"', begin );
        Ogre::String included;
        if ( Ogre::String::npos == end || depth >= MaxIncludeDepth )
        {
            problem = "the shader file " + path + " has an #include without an end or files that include each other";
            return false;
        }
        if ( !LoadShaderSource( source.substr( begin, end - begin ).c_str(), included, problem, depth + 1 ) )
            return false;
        source.replace( place, end + 1 - place, included );
        place = source.find( Directive, place + included.size() );
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
COgreNextLowLevelProgram::Make( const char* name, Ogre::GpuProgramType type, const char* source, const char* entryPoint, Ogre::PrefabRootLayout::PrefabRootLayout layout, CORE::CString& problem,
                                const CORE::CString& defines )
{GUCEF_TRACE;

    Ogre::HighLevelGpuProgramManager& programs = Ogre::HighLevelGpuProgramManager::getSingleton();
    Ogre::HighLevelGpuProgramPtr existing = programs.getByName( name );
    if ( existing )
    {
        if ( !existing->hasCompileError() )
            return true;
        problem = CORE::CString( "the program " ) + name + " does not compile";
        return false;
    }
    const char* language = FindShadingLanguage();
    if ( GUCEF_NULL == language )
    {
        problem = "the render system has none of the shading languages of the programs";
        return false;
    }

    const bool vertex = Ogre::GPT_VERTEX_PROGRAM == type;
    const bool hlsl = 0 == strcmp( language, "hlsl" );
    Ogre::String text;
    if ( !LoadShaderSource( CORE::CString( source ) + ( hlsl ? ".hlsl" : ( vertex ? "_vs.glsl" : "_fs.glsl" ) ), text, problem ) )
        return false;

    Ogre::HighLevelGpuProgramPtr program = programs.createProgram( name, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME, language, type );
    program->setPrefabRootLayout( layout );
    program->setReplaceVersionMacro( true );
    program->setSource( text );
    if ( !defines.IsNULLOrEmpty() )
        program->setParameter( "preprocessor_defines", defines.STL_String() );
    if ( hlsl )
    {
        program->setParameter( "entry_point", Ogre::String( entryPoint ) + ( vertex ? "VS" : "PS" ) );
        program->setParameter( "target", vertex ? "vs_4_0" : "ps_4_0" );
    }
    program->load();
    if ( !program->isLoaded() || program->hasCompileError() )
    {
        problem = CORE::CString( "the program " ) + name + " does not compile";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
