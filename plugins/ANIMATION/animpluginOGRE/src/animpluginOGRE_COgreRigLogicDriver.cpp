/*
 *  animpluginOGRE: drives the rig logic of a face: raw controls in, joint corrections and morph weights out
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

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICFILE_H
#include "animpluginOGRE_CRigLogicFile.h"
#define GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICFILE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICFILE_H ? */

#include "animpluginOGRE_COgreRigLogicDriver.h"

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

COgreRigLogicDriver::COgreRigLogicDriver( void )
    : m_modifier()
    , m_sink()
    , m_skeleton()
    , m_applier( GUCEF_NULL )
    , m_parameters()
    , m_model()
    , m_drivenShapes( 0 )
    , m_isBound( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreRigLogicDriver::~COgreRigLogicDriver()
{GUCEF_TRACE;

    Unbind();
}

/*-------------------------------------------------------------------------*/

bool
COgreRigLogicDriver::Bind( const ANIMATION::CRigLogicDefinition& definition, const ANIMATION::TSkeletonDefinitionPtr& skeleton, COgreMorphWeightApplier* applier, CORE::CString& problem )
{GUCEF_TRACE;

    Unbind();
    if ( skeleton.IsNULL() )
    {
        problem = "the rig logic needs a skeleton definition";
        return false;
    }
    if ( !m_modifier.SetDefinition( definition, problem ) )
    {
        problem = "the rig logic is not valid: " + problem;
        return false;
    }
    if ( !m_modifier.BindParameters( m_parameters, problem ) || !m_modifier.Bind( *skeleton, GUCEF_NULL, problem ) )
    {
        problem = "the rig logic cannot be bound to the skeleton: " + problem;
        return false;
    }
    m_skeleton = skeleton;
    m_applier = applier;
    m_drivenShapes = 0;
    if ( GUCEF_NULL != applier )
    {
        m_drivenShapes = m_sink.Bind( m_modifier.GetDefinition(), *applier );
        m_modifier.SetWeightSink( &m_sink );
    }
    else
        m_modifier.SetWeightSink( GUCEF_NULL );
    m_model.Reserve( skeleton->GetBoneCount() );
    m_isBound = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreRigLogicDriver::Load( const Ogre::String& resourceName, const Ogre::String& group, const ANIMATION::TSkeletonDefinitionPtr& skeleton, COgreMorphWeightApplier* applier, CORE::CString& problem )
{GUCEF_TRACE;

    ANIMATION::CRigLogicDefinition definition;
    return CRigLogicFile::Load( resourceName, group, definition, problem ) && Bind( definition, skeleton, applier, problem );
}

/*-------------------------------------------------------------------------*/

void
COgreRigLogicDriver::Unbind( void )
{GUCEF_TRACE;

    m_modifier.SetWeightSink( GUCEF_NULL );
    m_sink.Unbind();
    m_skeleton = ANIMATION::TSkeletonDefinitionPtr();
    m_applier = GUCEF_NULL;
    m_drivenShapes = 0;
    m_isBound = false;
}

/*-------------------------------------------------------------------------*/

bool
COgreRigLogicDriver::IsBound( void ) const
{GUCEF_TRACE;

    return m_isBound;
}

/*-------------------------------------------------------------------------*/

bool
COgreRigLogicDriver::SetControl( const CORE::CString& name, Float32 value )
{GUCEF_TRACE;

    return SetRawControl( name, value ) || SetGuiControl( name, value );
}

/*-------------------------------------------------------------------------*/

bool
COgreRigLogicDriver::SetRawControl( const CORE::CString& name, Float32 value )
{GUCEF_TRACE;

    return m_isBound && m_modifier.GetInstance().SetRawControl( name, value );
}

/*-------------------------------------------------------------------------*/

bool
COgreRigLogicDriver::SetGuiControl( const CORE::CString& name, Float32 value )
{GUCEF_TRACE;

    return m_isBound && m_modifier.GetInstance().SetGuiControl( name, value );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreRigLogicDriver::GetDrivenBlendShapeCount( void ) const
{GUCEF_TRACE;

    return m_drivenShapes;
}

/*-------------------------------------------------------------------------*/

bool
COgreRigLogicDriver::Update( Float32 dt, ANIMATION::CPose& local ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    if ( !m_isBound || local.GetBoneCount() != m_skeleton->GetBoneCount() )
        return false;
    ANIMATION::CTransformHierarchySolver::LocalToModel( *m_skeleton, local, m_model );
    m_modifier.Update( dt, m_parameters );
    m_modifier.Apply( local, m_model, 1.0f );
    if ( GUCEF_NULL != m_applier )
        m_applier->Apply();
    return true;
}

/*-------------------------------------------------------------------------*/

ANIMATION::CRigLogicPoseModifier&
COgreRigLogicDriver::GetModifier( void )
{GUCEF_TRACE;

    return m_modifier;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
