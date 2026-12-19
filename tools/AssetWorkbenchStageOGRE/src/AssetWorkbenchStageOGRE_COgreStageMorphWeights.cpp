/*
 *  AssetWorkbenchStageOGRE: the morph target weights of a model on Ogre 1.x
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H
#include "AssetWorkbenchStageOGRE_COgreStageModel.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H ? */

#include "AssetWorkbenchStageOGRE_COgreStageMorphWeights.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageMorphWeights::COgreStageMorphWeights( COgreStageModel& model )
    : CIStageMorphWeights()
    , m_model( model )
    , m_applier()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

COgreStageMorphWeights::~COgreStageMorphWeights()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

bool
COgreStageMorphWeights::Attach( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    return m_applier.Attach( m_model.GetEntity() );
}

/*-------------------------------------------------------------------------*/

void
COgreStageMorphWeights::Detach( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_applier.Detach();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageMorphWeights::IsAttached( void ) const
{GUCEF_TRACE;

    return m_applier.IsAttached();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageMorphWeights::GetWeightCount( void ) const
{GUCEF_TRACE;

    return m_applier.GetWeightCount();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreStageMorphWeights::GetWeightName( UInt32 index ) const
{GUCEF_TRACE;

    return m_applier.GetWeightName( index );
}

/*-------------------------------------------------------------------------*/

Int32
COgreStageMorphWeights::FindWeight( const CORE::CString& name ) const
{GUCEF_TRACE;

    return m_applier.FindWeight( name );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageMorphWeights::SetWeight( UInt32 index, Float32 weight )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    return m_applier.SetWeight( index, weight );
}

/*-------------------------------------------------------------------------*/

Float32
COgreStageMorphWeights::GetWeight( UInt32 index ) const
{GUCEF_TRACE;

    return m_applier.GetWeight( index );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageMorphWeights::SampleMeshAnimation( const CORE::CString& clipName, Float32 time )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    return m_applier.SampleMeshAnimation( clipName, time );
}

/*-------------------------------------------------------------------------*/

void
COgreStageMorphWeights::Apply( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_applier.Apply();
}

/*-------------------------------------------------------------------------*/

void
COgreStageMorphWeights::GetPoseAnimations( CORE::CString::StringVector& names, GUCEF::vector< UInt32 >& lengthsInMs ) const
{GUCEF_TRACE;

    // the animation the applier made for itself is not one of the animations of the mesh
    CORE::CString::StringVector allNames;
    GUCEF::vector< UInt32 > allLengths;
    m_model.GetPoseAnimations( allNames, allLengths );
    names.clear();
    lengthsInMs.clear();
    for ( size_t a=0; a<allNames.size(); ++a )
    {
        if ( allNames[ a ] == ANIMPLUGINOGRE::COgreMorphWeightApplier::ManualAnimationName )
            continue;
        names.push_back( allNames[ a ] );
        lengthsInMs.push_back( allLengths[ a ] );
    }
}

/*-------------------------------------------------------------------------*/

const ANIMPLUGINOGRE::COgreMorphWeightApplier&
COgreStageMorphWeights::GetApplier( void ) const
{GUCEF_TRACE;

    return m_applier;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
