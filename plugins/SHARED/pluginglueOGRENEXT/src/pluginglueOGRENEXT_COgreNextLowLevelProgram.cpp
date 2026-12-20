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

/** The language that the render system in use takes; NULL for none of the four */
const char*
FindShadingLanguage( void )
{GUCEF_TRACE;

    static const char* const languages[ 4 ] = { "glslvk", "hlsl", "glsl", "metal" };
    for ( UInt32 i=0; i<4; ++i )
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

/*-------------------------------------------------------------------------*/

/**
 *  Metal has no uniforms outside of a function. The uniforms of a source that is written for all languages are members of a struct that
 *  gucefUniforms points to: every line "uniform <type> <name>" between GUCEF_UNIFORMS_BEGIN and GUCEF_UNIFORMS_END gets a line
 *  "#define <name> gucefUniforms-><name>" behind the struct, so that the rest of the source uses the name alone as in the other languages
 */
bool
NameMetalUniforms( Ogre::String& source, CORE::CString& problem )
{GUCEF_TRACE;

    static const char Begin[] = "\nGUCEF_UNIFORMS_BEGIN";
    static const char End[] = "\nGUCEF_UNIFORMS_END";
    static const char Uniform[] = "\nuniform ";

    Ogre::String::size_type begin = source.find( Begin );
    while ( Ogre::String::npos != begin )
    {
        const Ogre::String::size_type end = source.find( End, begin );
        if ( Ogre::String::npos == end )
        {
            problem = "the source has GUCEF_UNIFORMS_BEGIN without GUCEF_UNIFORMS_END";
            return false;
        }
        Ogre::String names;
        Ogre::String::size_type place = source.find( Uniform, begin );
        while ( place < end )
        {
            const Ogre::String::size_type typeEnd = source.find( ' ', place + sizeof( Uniform ) - 1 );
            const Ogre::String::size_type nameEnd = source.find_first_of( " [;", typeEnd + 1 );
            if ( Ogre::String::npos == typeEnd || nameEnd >= end )
            {
                problem = "the source has a uniform without a name";
                return false;
            }
            const Ogre::String name = source.substr( typeEnd + 1, nameEnd - typeEnd - 1 );
            names += "\n#define " + name + " gucefUniforms->" + name;
            place = source.find( Uniform, nameEnd );
        }
        const Ogre::String::size_type behind = end + sizeof( End ) - 1;
        source.insert( behind, names );
        begin = source.find( Begin, behind + names.size() );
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
COgreNextLowLevelProgram::GetSource( const char* source, const char* language, Ogre::GpuProgramType type, Ogre::String& text, CORE::CString& problem )
{GUCEF_TRACE;

    if ( 0 == strcmp( language, "metal" ) )
        return LoadShaderSource( CORE::CString( source ) + ".metal", text, problem ) && NameMetalUniforms( text, problem );
    if ( 0 == strcmp( language, "hlsl" ) )
        return LoadShaderSource( CORE::CString( source ) + ".hlsl", text, problem );
    return LoadShaderSource( CORE::CString( source ) + ( Ogre::GPT_VERTEX_PROGRAM == type ? "_vs.glsl" : "_fs.glsl" ), text, problem );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLowLevelProgram::Make( const char* name, Ogre::GpuProgramType type, const char* source, const char* entryPoint, Ogre::PrefabRootLayout::PrefabRootLayout layout, CORE::CString& problem,
                                const CORE::CString& defines, const char* vertexProgram )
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
    const bool metal = 0 == strcmp( language, "metal" );
    if ( metal && !vertex && GUCEF_NULL == vertexProgram )
    {
        problem = CORE::CString( "the fragment program " ) + name + " has no vertex program, which Metal needs to find its parameters";
        return false;
    }
    Ogre::String text;
    if ( !GetSource( source, language, type, text, problem ) )
        return false;

    Ogre::HighLevelGpuProgramPtr program = programs.createProgram( name, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME, language, type );
    program->setPrefabRootLayout( layout );
    program->setReplaceVersionMacro( true );
    program->setSource( text );
    if ( !defines.IsNULLOrEmpty() )
        program->setParameter( "preprocessor_defines", defines.STL_String() );
    if ( hlsl || metal )
        program->setParameter( "entry_point", Ogre::String( entryPoint ) + ( vertex ? "VS" : "PS" ) );
    if ( hlsl )
        program->setParameter( "target", vertex ? "vs_4_0" : "ps_4_0" );
    if ( metal && !vertex )
        program->setParameter( "shader_reflection_pair_hint", vertexProgram );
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
