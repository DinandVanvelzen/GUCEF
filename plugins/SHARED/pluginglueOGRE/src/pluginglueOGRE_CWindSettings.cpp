/*
 *  pluginglueOGRE: the wind of the scene, published to the material graphs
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#include "pluginglueOGRE_CMaterialParameterCollectionRegistry.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#include "pluginglueOGRE_CWindSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H ? */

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

CWindSettings::CWindSettings( CMaterialParameterCollectionRegistry& registry )
    : m_registry( registry )
    , m_direction( 1.0f, 0.0f, 0.0f )
    , m_speed( 0.0f )
    , m_strength( 0.0f )
    , m_minGust( 0.0f )
    , m_maxGust( 0.0f )
    , m_gustFrequency( 0.0f )
{GUCEF_TRACE;

    Publish();
}

/*-------------------------------------------------------------------------*/

CWindSettings::~CWindSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWindSettings::Publish( void )
{GUCEF_TRACE;

    const char* const collection = CMaterialParameterCollectionRegistry::WindCollectionName;
    const Float32 direction[ 4 ] = { m_direction.x, m_direction.y, m_direction.z, 0.0f };
    m_registry.SetVector( collection, "direction", direction );
    m_registry.SetScalar( collection, "speed", m_speed );
    m_registry.SetScalar( collection, "strength", m_strength );
    m_registry.SetScalar( collection, "minGust", m_minGust );
    m_registry.SetScalar( collection, "maxGust", m_maxGust );
    m_registry.SetScalar( collection, "gustFrequency", m_gustFrequency );
}

/*-------------------------------------------------------------------------*/

void
CWindSettings::SetDirection( const MATH::TFloat32Vector3D& direction )
{GUCEF_TRACE;

    MATH::TFloat32Vector3D unit;
    if ( !direction.TryNormalize( unit, 0.0f ) )
        return;
    m_direction = unit;
    Publish();
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Vector3D&
CWindSettings::GetDirection( void ) const
{GUCEF_TRACE;

    return m_direction;
}

/*-------------------------------------------------------------------------*/

void
CWindSettings::SetSpeed( Float32 speed )
{GUCEF_TRACE;

    m_speed = speed;
    Publish();
}

/*-------------------------------------------------------------------------*/

Float32
CWindSettings::GetSpeed( void ) const
{GUCEF_TRACE;

    return m_speed;
}

/*-------------------------------------------------------------------------*/

void
CWindSettings::SetStrength( Float32 strength )
{GUCEF_TRACE;

    m_strength = strength;
    Publish();
}

/*-------------------------------------------------------------------------*/

Float32
CWindSettings::GetStrength( void ) const
{GUCEF_TRACE;

    return m_strength;
}

/*-------------------------------------------------------------------------*/

void
CWindSettings::SetGusts( Float32 minGust, Float32 maxGust, Float32 gustFrequency )
{GUCEF_TRACE;

    m_minGust = minGust;
    m_maxGust = maxGust;
    m_gustFrequency = gustFrequency;
    Publish();
}

/*-------------------------------------------------------------------------*/

Float32
CWindSettings::GetMinGust( void ) const
{GUCEF_TRACE;

    return m_minGust;
}

/*-------------------------------------------------------------------------*/

Float32
CWindSettings::GetMaxGust( void ) const
{GUCEF_TRACE;

    return m_maxGust;
}

/*-------------------------------------------------------------------------*/

Float32
CWindSettings::GetGustFrequency( void ) const
{GUCEF_TRACE;

    return m_gustFrequency;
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
