/*
 *  pluginglueOGRE: the run time values of the material parameter collections and the clock of the material graphs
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#include "pluginglueOGRE_CMaterialParameterCollectionRegistry.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CMaterialParameterCollectionRegistry::WindCollectionName = "gucef:wind";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialParameterCollectionRegistry::CMaterialParameterCollectionRegistry( void )
    : Ogre::FrameListener()
    , m_values()
    , m_revision( 0 )
    , m_time( 0.0 )
    , m_gameTime( 0.0 )
    , m_gameDelta( 0.0 )
    , m_isAdvancingWithFrames( true )
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialParameterCollectionRegistry::~CMaterialParameterCollectionRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialParameterCollectionRegistry::MakeKey( const CORE::CString& collectionName, const CORE::CString& parameterName )
{GUCEF_TRACE;

    // a resource name has no line feed: the pair is unique
    return collectionName + "\n" + parameterName;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialParameterCollectionRegistry::Load( const CORE::CString& resourceName, CORE::CString& problem, const CORE::CString& group )
{GUCEF_TRACE;

    CORE::CDataNode document;
    if ( !CMaterialGraphLibrary::LoadDocument( resourceName, group, document, problem ) )
        return false;
    const CORE::CDataNode* root = &document;
    if ( root->GetName().IsNULLOrEmpty() && 1 == root->GetNrOfChildNodes() && root->GetFirstChild()->HasChildren() )
        root = root->GetFirstChild();
    MATERIAL::CMaterialParameterCollection collection;
    if ( !collection.Deserialize( *root ) || !collection.IsValid( problem ) )
    {
        if ( problem.IsNULLOrEmpty() )
            problem = "the resource " + resourceName + " is no material parameter collection";
        return false;
    }
    Load( resourceName, collection );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaterialParameterCollectionRegistry::Load( const CORE::CString& collectionName, const MATERIAL::CMaterialParameterCollection& collection )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( MATERIAL::CMaterialParameterCollection::TScalarMap::const_iterator i = collection.scalars.begin(); i != collection.scalars.end(); ++i )
    {
        const CORE::CString key = MakeKey( collectionName, (*i).first );
        if ( m_values.end() == m_values.find( key ) )
            m_values[ key ] = MATERIAL::CMaterialParameterCollection::SVector( (*i).second, 0.0f, 0.0f, 0.0f );
    }
    for ( MATERIAL::CMaterialParameterCollection::TVectorMap::const_iterator i = collection.vectors.begin(); i != collection.vectors.end(); ++i )
    {
        const CORE::CString key = MakeKey( collectionName, (*i).first );
        if ( m_values.end() == m_values.find( key ) )
            m_values[ key ] = (*i).second;
    }
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

void
CMaterialParameterCollectionRegistry::SetScalar( const CORE::CString& collectionName, const CORE::CString& parameterName, Float32 value )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_values[ MakeKey( collectionName, parameterName ) ] = MATERIAL::CMaterialParameterCollection::SVector( value, 0.0f, 0.0f, 0.0f );
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

void
CMaterialParameterCollectionRegistry::SetVector( const CORE::CString& collectionName, const CORE::CString& parameterName, const Float32 value[ 4 ] )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_values[ MakeKey( collectionName, parameterName ) ] = MATERIAL::CMaterialParameterCollection::SVector( value[ 0 ], value[ 1 ], value[ 2 ], value[ 3 ] );
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialParameterCollectionRegistry::GetValue( const CORE::CString& collectionName, const CORE::CString& parameterName, Float32 value[ 4 ] ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TValueMap::const_iterator found = m_values.find( MakeKey( collectionName, parameterName ) );
    if ( found == m_values.end() )
        return false;
    for ( UInt32 c=0; c<4; ++c )
        value[ c ] = (*found).second.value[ c ];
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialParameterCollectionRegistry::GetRevision( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_revision;
}

/*-------------------------------------------------------------------------*/

void
CMaterialParameterCollectionRegistry::SetTime( Float64 seconds )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_time = seconds;
}

/*-------------------------------------------------------------------------*/

Float64
CMaterialParameterCollectionRegistry::GetTime( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_time;
}

/*-------------------------------------------------------------------------*/

void
CMaterialParameterCollectionRegistry::SetGameTime( Float64 seconds )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_gameTime = seconds;
}

/*-------------------------------------------------------------------------*/

Float64
CMaterialParameterCollectionRegistry::GetGameTime( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_gameTime;
}

/*-------------------------------------------------------------------------*/

void
CMaterialParameterCollectionRegistry::SetGameDelta( Float64 seconds )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_gameDelta = seconds;
}

/*-------------------------------------------------------------------------*/

Float64
CMaterialParameterCollectionRegistry::GetGameDelta( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_gameDelta;
}

/*-------------------------------------------------------------------------*/

void
CMaterialParameterCollectionRegistry::Advance( Float64 seconds )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_time += seconds;
    m_gameTime += seconds;
    m_gameDelta = seconds;
}

/*-------------------------------------------------------------------------*/

void
CMaterialParameterCollectionRegistry::SetIsAdvancingWithFrames( bool isAdvancing )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_isAdvancingWithFrames = isAdvancing;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialParameterCollectionRegistry::IsAdvancingWithFrames( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_isAdvancingWithFrames;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialParameterCollectionRegistry::frameStarted( const Ogre::FrameEvent& evt )
{GUCEF_TRACE;

    if ( IsAdvancingWithFrames() )
        Advance( (Float64) evt.timeSinceLastFrame );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
