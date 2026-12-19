/*
 *  pluginglueOGRE: the subsurface profiles of the subsurface profile shading model by resource name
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACEPROFILELIBRARY_H
#include "pluginglueOGRE_CSubsurfaceProfileLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACEPROFILELIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACEPROFILELIBRARY_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSubsurfaceProfileLibrary::CSubsurfaceProfileLibrary( void )
    : m_profiles()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSubsurfaceProfileLibrary::~CSubsurfaceProfileLibrary()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceProfileLibrary::Load( const CORE::CString& resourceName, CORE::CString& problem, const CORE::CString& group )
{GUCEF_TRACE;

    if ( IsLoaded( resourceName ) )
        return true;
    CORE::CDataNode document;
    if ( !CMaterialGraphLibrary::LoadDocument( resourceName, group, document, problem ) )
        return false;
    // the codec gives the document as the root, or the root as the only child of an unnamed node
    const CORE::CDataNode* root = &document;
    if ( root->GetName().IsNULLOrEmpty() && 1 == root->GetNrOfChildNodes() && root->GetFirstChild()->HasChildren() )
        root = root->GetFirstChild();
    MATERIAL::CSubsurfaceProfile profile;
    if ( "gupsss" != root->GetAttributeValueOrChildValueByName( "format" ).AsString() || !profile.Deserialize( *root ) )
    {
        problem = "the resource " + resourceName + " is no subsurface profile (format gupsss)";
        return false;
    }
    return Add( resourceName, profile, problem );
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceProfileLibrary::Add( const CORE::CString& resourceName, const MATERIAL::CSubsurfaceProfile& profile, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CString validation;
    if ( !profile.IsValid( validation ) )
    {
        problem = "the subsurface profile " + resourceName + " is refused: " + validation;
        return false;
    }
    const CORE::CString unsupported = profile.GetUnsupportedControls();
    if ( !unsupported.IsNULLOrEmpty() )
    {
        problem = "the subsurface profile " + resourceName + " is refused: the runtime does not have the control " + unsupported + ": " + profile.GetUnsupportedControlReasons();
        return false;
    }
    MT::CScopeMutex lock( m_lock );
    m_profiles[ resourceName ] = profile;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceProfileLibrary::IsLoaded( const CORE::CString& resourceName ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_profiles.end() != m_profiles.find( resourceName );
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceProfileLibrary::GetProfile( const CORE::CString& resourceName, MATERIAL::CSubsurfaceProfile& profile ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TProfileMap::const_iterator found = m_profiles.find( resourceName );
    if ( found == m_profiles.end() )
        return false;
    profile = (*found).second;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSubsurfaceProfileLibrary::Clear( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_profiles.clear();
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
