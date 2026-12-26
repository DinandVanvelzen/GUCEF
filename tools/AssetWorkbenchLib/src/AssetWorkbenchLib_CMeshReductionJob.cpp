/*
 *  AssetWorkbenchLib: the conversion of a model with fewer triangles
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

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#include "AssetConverterLib_CRigEditDocument.h"
#define ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#include "AssetWorkbenchLib_CAssetLoadControl.h"
#define ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADCONTROL_H ? */

#ifndef ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#include "AssetWorkbenchLib_CSourceModelReader.h"
#define ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#endif /* ASSETWORKBENCHLIB_CSOURCEMODELREADER_H ? */

#include "AssetWorkbenchLib_CMeshReductionJob.h"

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

CMeshReductionJob::CMeshReductionJob( const CPackAssetConverter::SRequest& request )
    : CIAssetLoadJob()
    , m_request( request )
    , m_result()
    , m_destination()
    , m_rigDocument()
    , m_cookTarget()
    , m_originalPath()
    , m_reducedScene()
    , m_originalScene()
    , m_hasReducedScene( false )
    , m_hasOriginalScene( false )
    , m_copied()
    , m_problem()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
CMeshReductionJob::CMeshReductionJob( const CPackAssetConverter::SRequest& request, const CORE::CString& destinationVfsFolder )
    : CIAssetLoadJob()
    , m_request( request )
    , m_result()
    , m_destination( destinationVfsFolder )
    , m_rigDocument()
    , m_cookTarget()
    , m_originalPath()
    , m_reducedScene()
    , m_originalScene()
    , m_hasReducedScene( false )
    , m_hasOriginalScene( false )
    , m_copied()
    , m_problem()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
CMeshReductionJob::~CMeshReductionJob()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
void
CMeshReductionJob::SetRigDocument( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    m_rigDocument = vfsPath;
}
/*-------------------------------------------------------------------------*/
void
CMeshReductionJob::SetSceneReading( const CORE::CString& cookTarget, const CORE::CString& originalVfsPath )
{GUCEF_TRACE;

    m_cookTarget = cookTarget;
    m_originalPath = originalVfsPath;
}
/*-------------------------------------------------------------------------*/
void
CMeshReductionJob::ReadScenes( const CAssetLoadControl& control )
{GUCEF_TRACE;

    if ( m_cookTarget.IsNULLOrEmpty() )
        return;
    // a scene that cannot be read is no failure of the reduction: showing the model reads the file again and reports the reason.
    // The control is not given to the reader, whose progress starts at zero again
    CORE::CString problem;
    if ( !control.IsCancelled() && !m_result.mainFile.IsNULLOrEmpty() )
    {
        m_hasReducedScene = CSourceModelReader::Read( m_result.mainFile, m_cookTarget, GUCEF_NULL, m_reducedScene, problem );
        if ( !m_hasReducedScene )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CMeshReductionJob: The reduced model " << m_result.mainFile << " cannot be read ahead: " << problem );
    }
    if ( !control.IsCancelled() && !m_originalPath.IsNULLOrEmpty() )
    {
        m_hasOriginalScene = CSourceModelReader::Read( m_originalPath, m_cookTarget, GUCEF_NULL, m_originalScene, problem );
        if ( !m_hasOriginalScene )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CMeshReductionJob: The original model " << m_originalPath << " cannot be read ahead: " << problem );
    }
}

/*-------------------------------------------------------------------------*/

bool
CMeshReductionJob::PlaceRigDocument( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString place = "/" + CPackAssetConverter::GetCacheMountPoint( m_request ) + "/intermediate/" + ASSETCONVERTER::CRigEditDocument::GetDocumentPath( m_request.assetPath );
    if ( m_rigDocument.IsNULLOrEmpty() || !vfs.FileExists( m_rigDocument ) )
    {
        if ( !vfs.FileExists( place ) || vfs.DeleteFile( place, true ) )
            return true;
        m_problem = "The rig edits of an earlier conversion cannot be taken away: " + place;
        return false;
    }
    CORE::CDynamicBuffer content;
    vfs.CreateDir( "/" + ASSETCONVERTER::CVfsPaths::FolderOf( place ) );
    if ( vfs.LoadFile( content, m_rigDocument ) && vfs.StoreAsFile( place, content, 0, true ) )
        return true;
    m_problem = "The rig edits of the model cannot be read: " + m_rigDocument;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMeshReductionJob::ReportsProgress( void ) const
{GUCEF_TRACE;

    return !IsCopy();
}
/*-------------------------------------------------------------------------*/
bool
CMeshReductionJob::IsCopy( void ) const
{GUCEF_TRACE;

    return !m_destination.IsNULLOrEmpty();
}
/*-------------------------------------------------------------------------*/
bool
CMeshReductionJob::Prepare( CAssetLoadControl& control )
{GUCEF_TRACE;

    if ( IsCopy() )
        return CPackAssetConverter::CopyModel( m_request, m_destination, m_copied, m_problem );
    if ( m_request.converter.IsNULLOrEmpty() &&
         !CSourceModelReader::FindImporterName( m_request.sourceFolder + "/" + m_request.assetPath, m_request.converter, m_problem ) )
        return false;
    if ( !PlaceRigDocument() )
        return false;
    if ( CPackAssetConverter::Convert( m_request, m_result, &control ) )
    {
        ReadScenes( control );
        return true;
    }
    m_problem = m_result.problem.IsNULLOrEmpty() ? CORE::CString( "The conversion failed" ) : m_result.problem;
    return false;
}
/*-------------------------------------------------------------------------*/
CIAssetLoadJob::EStepResult
CMeshReductionJob::Step( void )
{GUCEF_TRACE;

    return STEP_DONE;
}
/*-------------------------------------------------------------------------*/
void
CMeshReductionJob::Discard( void )
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
CORE::CString
CMeshReductionJob::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}
/*-------------------------------------------------------------------------*/
const CPackAssetConverter::SResult&
CMeshReductionJob::GetResult( void ) const
{GUCEF_TRACE;

    return m_result;
}
/*-------------------------------------------------------------------------*/
const ASSETCONVERTER::CAssetScene*
CMeshReductionJob::GetReducedScene( void ) const
{GUCEF_TRACE;

    return m_hasReducedScene ? &m_reducedScene : GUCEF_NULL;
}
/*-------------------------------------------------------------------------*/
const ASSETCONVERTER::CAssetScene*
CMeshReductionJob::GetOriginalScene( void ) const
{GUCEF_TRACE;

    return m_hasOriginalScene ? &m_originalScene : GUCEF_NULL;
}
/*-------------------------------------------------------------------------*/
const CORE::CString::StringVector&
CMeshReductionJob::GetCopiedFiles( void ) const
{GUCEF_TRACE;

    return m_copied;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
