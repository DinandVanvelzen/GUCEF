/*
 *  AssetWorkbenchLib: a set of line segments on an Ogre manual object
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H ? */

#include "AssetWorkbenchLib_COgreStageLineSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageLineSet::COgreStageLineSet( CIWorkbenchStage& stage, Ogre::ManualObject* object )
    : CIStageLineSet()
    , m_stage( stage )
    , m_object( object )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreStageLineSet::~COgreStageLineSet()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::SetLines( const TStageLineVertexVector& lines )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_object )
        return;
    CWorkbenchStage::FillLineObject( *m_object, lines );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::Clear( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_object )
        return;
    m_object->clear();
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::SetVisible( bool visible )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_object )
        return;
    m_object->setVisible( visible );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::SetVisibilityKind( EStageVisibilityKind kind )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_object )
        return;
    m_object->setVisibilityFlags( (Ogre::uint32) kind );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::Attach( Ogre::ManualObject* object )
{GUCEF_TRACE;

    m_object = object;
}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::Detach( void )
{GUCEF_TRACE;

    m_object = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::ManualObject*
COgreStageLineSet::GetManualObject( void ) const
{GUCEF_TRACE;

    return m_object;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
