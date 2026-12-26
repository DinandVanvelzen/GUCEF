/*
 *  AssetWorkbenchLib: which two models a surface inspection compares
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

#include <algorithm>

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONSUBJECT_H
#include "AssetWorkbenchLib_CSurfaceInspectionSubject.h"
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONSUBJECT_H
#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONSUBJECT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSUBMESH_H
#include "AssetConverterLib_CAssetSubMesh.h"
#define ASSETCONVERTERLIB_CASSETSUBMESH_H
#endif /* ASSETCONVERTERLIB_CASSETSUBMESH_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#include "AssetConverterLib_CPackBuildStep.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#include "AssetConverterLib_CSurfaceTransferSettings.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#include "AssetConverterLib_CTransferSurfacePostProcessor.h"
#define ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#include "AssetWorkbenchLib_CPackProjectSession.h"
#define ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#endif /* ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H ? */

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

CSurfaceInspectionSubject::CSurfaceInspectionSubject( void )
    : m_source()
    , m_result()
    , m_resultFolder()
    , m_assetPath()
    , m_itemId()
    , m_wantedDensity( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionSubject::SetResult( const CORE::CString& vfsPath, const CORE::CString& intermediateVfsFolder, const CORE::CString& assetPath )
{GUCEF_TRACE;

    m_result = vfsPath;
    m_resultFolder = intermediateVfsFolder;
    m_assetPath = assetPath;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionSubject::operator==( const CSurfaceInspectionSubject& other ) const
{GUCEF_TRACE;

    return m_source == other.m_source && m_result == other.m_result && m_resultFolder == other.m_resultFolder && m_assetPath == other.m_assetPath && m_itemId == other.m_itemId &&
           m_wantedDensity == other.m_wantedDensity;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionSubject::operator!=( const CSurfaceInspectionSubject& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CPackBuildStep*
CSurfaceInspectionSubject::FindConversion( const ASSETCONVERTER::CPackBuildPlan& plan, const CORE::CString& itemId, const CORE::CString& variant )
{GUCEF_TRACE;

    const ASSETCONVERTER::CPackBuildStep* found = GUCEF_NULL;
    for ( size_t s=0; s<plan.GetSteps().size(); ++s )
    {
        const ASSETCONVERTER::CPackBuildStep& step = plan.GetSteps()[ s ];
        if ( step.GetItemId() != itemId || ASSETCONVERTER::CPackBuildStep::OperationConvert != step.GetOperation() ||
             ( !variant.IsNULLOrEmpty() && step.GetVariants().end() == std::find( step.GetVariants().begin(), step.GetVariants().end(), variant ) ) )
            continue;
        if ( ASSETCONVERTER::PACKBUILDSTEPSTATE_EXISTS == step.GetState() && !step.GetResultFiles().empty() )
            return &step;
        if ( GUCEF_NULL == found )
            found = &step;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionSubject::MakeOfItem( const CPackProjectSession& session, const CORE::CString& itemId, const CORE::CString& variant, CSurfaceInspectionSubject& subject, CORE::CString& reason )
{GUCEF_TRACE;

    subject = CSurfaceInspectionSubject();
    const ASSETCONVERTER::CPackProjectItem* item = session.GetProject().FindItem( itemId );
    if ( GUCEF_NULL == item || "model" != item->GetType() )
    {
        reason = "The item is no model";
        return false;
    }
    CORE::CString source;
    if ( !session.GetSourcePath( itemId, source, reason ) )
        return false;
    subject.SetSource( CAssetMounter::NormalizePath( source ) );
    subject.SetItemId( itemId );
    const ASSETCONVERTER::CPackBuildStep* step = FindConversion( session.GetPlan(), itemId, variant );
    if ( GUCEF_NULL == step )
        return true;
    if ( ASSETCONVERTER::PACKBUILDSTEPSTATE_EXISTS == step->GetState() && !step->GetResultFiles().empty() )
        subject.SetResult( ASSETCONVERTER::CVfsPaths::Join( step->GetResultVfsFolder(), step->GetResultFiles()[ 0 ] ), step->GetResultVfsFolder(), item->GetLink().GetAssetPath() );
    const CORE::CDataNode* rules = step->GetSettings().FindChild( "rules" );
    const CORE::CDataNode* transfer = GUCEF_NULL != rules ? rules->FindChild( ASSETCONVERTER::CTransferSurfacePostProcessor::TypeName ) : GUCEF_NULL;
    ASSETCONVERTER::CSurfaceTransferSettings settings;
    CORE::CString problem;
    if ( GUCEF_NULL != transfer && settings.Deserialize( *transfer, problem ) && settings.m_pixelSizeAtNearest > 0.0f )
        subject.SetWantedDensity( settings.m_quality / settings.m_pixelSizeAtNearest );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSurfaceInspectionSubject::FindItemOfSource( const CPackProjectSession& session, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CORE::CString wanted = CAssetMounter::NormalizePath( vfsPath );
    const ASSETCONVERTER::CPackProject& project = session.GetProject();
    CORE::CString reason;
    for ( size_t i=0; session.IsOpen() && !wanted.IsNULLOrEmpty() && i<project.GetItems().size(); ++i )
    {
        CORE::CString source;
        if ( "model" == project.GetItems()[ i ].GetType() && session.GetSourcePath( project.GetItems()[ i ].GetId(), source, reason ) && wanted == CAssetMounter::NormalizePath( source ) )
            return project.GetItems()[ i ].GetId();
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
