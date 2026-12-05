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

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#include "gucefANIMATION_CAnimationJsonCodec.h"
#define GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#endif /* GUCEF_ANIMATION_CANIMATIONJSONCODEC_H ? */

#ifndef GUCEF_ANIMATION_CANIMGRAPHJSONCODEC_H
#include "gucefANIMATION_CAnimGraphJsonCodec.h"
#define GUCEF_ANIMATION_CANIMGRAPHJSONCODEC_H
#endif /* GUCEF_ANIMATION_CANIMGRAPHJSONCODEC_H ? */

#include "gucefANIMATION_CAnimationCodecRegistry.h"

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

/** The factory of the graph codec; a file static, so the layout of the registry class stays as it is */
static CORE::CTFactory< CIAnimationCodec, CAnimGraphJsonCodec, MT::CMutex > g_animGraphJsonFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationCodecRegistry::CAnimationCodecRegistry( void )
    : m_gucAnimFactory()
    , m_gucAnimJsonFactory()
    , m_gucSkelJsonFactory()
    , m_rigProfileJsonFactory()
    , m_rigMappingJsonFactory()
    , m_factory( false, false )
    , m_lock()
    , m_extensions()
{GUCEF_TRACE;

    CORE::CString::StringSet extensions;
    extensions.insert( CORE::CString( CGucAnimBinaryCodec::FileExtension ) );
    RegisterCodec( CORE::CString( CGucAnimBinaryCodec::TypeName ), m_gucAnimFactory, extensions );
    extensions.clear();
    extensions.insert( CORE::CString( CAnimationJsonCodec::ClipFileExtension ) );
    RegisterCodec( CORE::CString( CGucAnimJsonCodec::TypeName ), m_gucAnimJsonFactory, extensions );
    extensions.clear();
    extensions.insert( CORE::CString( CAnimationJsonCodec::SkeletonFileExtension ) );
    RegisterCodec( CORE::CString( CGucSkelJsonCodec::TypeName ), m_gucSkelJsonFactory, extensions );
    extensions.clear();
    extensions.insert( CORE::CString( CAnimationJsonCodec::RigProfileFileExtension ) );
    RegisterCodec( CORE::CString( CRigProfileJsonCodec::TypeName ), m_rigProfileJsonFactory, extensions );
    extensions.clear();
    extensions.insert( CORE::CString( CAnimationJsonCodec::RigMappingFileExtension ) );
    RegisterCodec( CORE::CString( CRigMappingJsonCodec::TypeName ), m_rigMappingJsonFactory, extensions );
    extensions.clear();
    extensions.insert( CORE::CString( CAnimationJsonCodec::GraphFileExtension ) );
    RegisterCodec( CORE::CString( CAnimGraphJsonCodec::TypeName ), g_animGraphJsonFactory, extensions );
}

/*-------------------------------------------------------------------------*/

CAnimationCodecRegistry::~CAnimationCodecRegistry()
{GUCEF_TRACE;

    m_factory.UnregisterAllConcreteFactories();
}

/*-------------------------------------------------------------------------*/

bool
CAnimationCodecRegistry::RegisterCodec( const CORE::CString& typeName, TCodecFactory& factory, const CORE::CString::StringSet& extensions )
{GUCEF_TRACE;

    if ( typeName.IsNULLOrEmpty() )
        return false;
    m_factory.RegisterConcreteFactory( typeName, &factory );

    MT::CObjectScopeLock lock( &m_lock );
    CORE::CString::StringSet& stored = m_extensions[ typeName ];
    stored.clear();
    CORE::CString::StringSet::const_iterator i = extensions.begin();
    while ( i != extensions.end() )
    {
        if ( !(*i).IsNULLOrEmpty() )
            stored.insert( (*i).Lowercase() );
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationCodecRegistry::UnregisterCodec( const CORE::CString& typeName )
{GUCEF_TRACE;

    {
        MT::CObjectScopeLock lock( &m_lock );
        m_extensions.erase( typeName );
    }
    if ( m_factory.IsConstructible( typeName ) )
        m_factory.UnregisterConcreteFactory( typeName );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationCodecRegistry::IsRegistered( const CORE::CString& typeName ) const
{GUCEF_TRACE;

    return m_factory.IsConstructible( typeName );
}

/*-------------------------------------------------------------------------*/

void
CAnimationCodecRegistry::ObtainTypeNames( CORE::CString::StringSet& typeNames ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    TExtensionMap::const_iterator i = m_extensions.begin();
    while ( i != m_extensions.end() )
    {
        typeNames.insert( (*i).first );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

CAnimationCodecRegistry::TCodecPtr
CAnimationCodecRegistry::CreateCodec( const CORE::CString& typeName ) const
{GUCEF_TRACE;

    try
    {
        if ( m_factory.IsConstructible( typeName ) )
            return m_factory.Create( typeName );
    }
    catch ( const std::exception& e )
    {
        GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_NORMAL, "AnimationCodecRegistry: Failed to create codec \"" << typeName << "\": " << e.what() );
    }
    return TCodecPtr();
}

/*-------------------------------------------------------------------------*/

bool
CAnimationCodecRegistry::TryGetTypeByHeader( const void* header, UInt32 headerSize, TAnimationDefinitionKind kind, CORE::CString& typeName ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == header || 0 == headerSize )
        return false;
    CORE::CString::StringSet typeNames;
    ObtainTypeNames( typeNames );
    CORE::CString::StringSet::const_iterator i = typeNames.begin();
    while ( i != typeNames.end() )
    {
        TCodecPtr codec = CreateCodec( *i );
        if ( !codec.IsNULL() && codec->CanHandle( kind ) && codec->CanRead( header, headerSize ) )
        {
            typeName = (*i);
            return true;
        }
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationCodecRegistry::TryGetTypeByPath( const CORE::CString& path, TAnimationDefinitionKind kind, CORE::CString& typeName ) const
{GUCEF_TRACE;

    const CORE::CString lowerPath = path.Lowercase();
    TExtensionMap extensions;
    {
        MT::CObjectScopeLock lock( &m_lock );
        extensions = m_extensions;
    }

    UInt32 bestLength = 0;
    TExtensionMap::const_iterator i = extensions.begin();
    while ( i != extensions.end() )
    {
        CORE::CString::StringSet::const_iterator e = (*i).second.begin();
        while ( e != (*i).second.end() )
        {
            const CORE::CString suffix = CORE::CString( "." ) + (*e);
            if ( suffix.Length() > bestLength && lowerPath.EndsWith( suffix ) )
            {
                TCodecPtr codec = CreateCodec( (*i).first );
                if ( !codec.IsNULL() && codec->CanHandle( kind ) )
                {
                    bestLength = suffix.Length();
                    typeName = (*i).first;
                }
            }
            ++e;
        }
        ++i;
    }
    return bestLength > 0;
}

/*-------------------------------------------------------------------------*/

CAnimationCodecRegistry::TCodecPtr
CAnimationCodecRegistry::CreateCodecForReading( const void* header, UInt32 headerSize, const CORE::CString& path, TAnimationDefinitionKind kind ) const
{GUCEF_TRACE;

    CORE::CString typeName;
    if ( TryGetTypeByHeader( header, headerSize, kind, typeName ) || TryGetTypeByPath( path, kind, typeName ) )
        return CreateCodec( typeName );
    return TCodecPtr();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
