/*
 *  pluginglueOGRE: gives the lights of a scene the light profiles their user data names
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H
#include "pluginglueOGRE_UserDataFunctions.h"
#define GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H
#include "pluginglueOGRE_CLightProfileBinder.h"
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H ? */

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

const Ogre::String&
CLightProfileBinder::GetUserDataKey( void )
{GUCEF_TRACE;

    static const Ogre::String key = "lightProfile";
    return key;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CLightProfileBinder::GetBindingKey( void )
{GUCEF_TRACE;

    static const Ogre::String key = "GucefLightProfile";
    return key;
}

/*-------------------------------------------------------------------------*/

Ogre::uint16
CLightProfileBinder::GetCustomParameterIndex( void )
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CLightProfileBinder::GetBoundProfile( const Ogre::Light& light, CORE::CString& profileName )
{GUCEF_TRACE;

    const Ogre::Any& bound = light.getUserObjectBindings().getUserAny( GetBindingKey() );
    if ( !bound.has_value() )
        return false;
    const Ogre::String* name = Ogre::any_cast< Ogre::String >( &bound );
    if ( GUCEF_NULL == name || name->empty() )
        return false;
    profileName = *name;
    return true;
}

/*-------------------------------------------------------------------------*/

CLightProfileBinder::CLightProfileBinder( CLightProfileLibrary& library )
    : m_library( &library )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLightProfileBinder::BindLight( Ogre::Light& light, const CORE::CString& profileName, CORE::CString& problem, const CORE::CString& group )
{GUCEF_TRACE;

    Float32 parameters[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    bool isBound = false;
    if ( !profileName.IsNULLOrEmpty() && m_library->Load( profileName, problem, group ) )
        isBound = m_library->GetShaderParameters( profileName, parameters );

    if ( isBound )
        light.getUserObjectBindings().setUserAny( GetBindingKey(), Ogre::Any( Ogre::String( profileName.C_String() ) ) );
    else
        light.getUserObjectBindings().eraseUserAny( GetBindingKey() );
    // every light gets the parameter: light_custom keeps the value of the previous light for a light without it
    light.setCustomParameter( GetCustomParameterIndex(), Ogre::Vector4f( parameters[ 0 ], parameters[ 1 ], parameters[ 2 ], parameters[ 3 ] ) );
    return isBound || profileName.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CLightProfileBinder::BindNode( Ogre::SceneNode& node, CORE::CString::StringVector& problems, const CORE::CString& group, UInt32& bound )
{GUCEF_TRACE;

    const Ogre::SceneNode::ObjectMap& objects = node.getAttachedObjects();
    for ( size_t i=0; i<objects.size(); ++i )
    {
        if ( Ogre::MOT_LIGHT != objects[ i ]->getMovableType() )
            continue;
        Ogre::Light& light = *static_cast< Ogre::Light* >( objects[ i ] );
        CORE::CString profileName;
        GetUserDataText( light.getUserObjectBindings(), GetUserDataKey(), profileName );
        CORE::CString problem;
        if ( !BindLight( light, profileName, problem, group ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CLightProfileBinder: the light " << light.getName() << " has no profile: " << problem );
            problems.push_back( problem );
        }
        else
        if ( !profileName.IsNULLOrEmpty() )
            ++bound;
    }
    const Ogre::Node::ChildNodeMap& children = node.getChildren();
    for ( size_t i=0; i<children.size(); ++i )
        BindNode( *static_cast< Ogre::SceneNode* >( children[ i ] ), problems, group, bound );
}

/*-------------------------------------------------------------------------*/

UInt32
CLightProfileBinder::BindScene( Ogre::SceneNode& root, CORE::CString::StringVector& problems, const CORE::CString& group )
{GUCEF_TRACE;

    UInt32 bound = 0;
    BindNode( root, problems, group, bound );
    return bound;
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
