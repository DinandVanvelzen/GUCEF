/*
 *  AssetWorkbenchLib: the outcome of a photo of the photobooth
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

#include "AssetWorkbenchLib_CPhotoboothResult.h"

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

CPhotoboothResult::CPhotoboothResult( void )
    : success( false )
    , problem()
    , picture()
    , tiles( 0 )
    , renderTileSize( 0 )
    , matted( false )
    , glowPixels( 0 )
    , renderMs( 0 )
    , processMs( 0 )
    , coverage()
    , thumbnail()
    , width( 0 )
    , height( 0 )
    , boundsX( 0 )
    , boundsY( 0 )
    , boundsWidth( 0 )
    , boundsHeight( 0 )
    , hasPivot( false )
    , pivotX( 0.0f )
    , pivotY( 0.0f )
    , lightRig()
    , cookTarget()
    , renderer()
    , outputFolder()
    , baseName()
    , mainFile()
    , sidecarFile()
    , files()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPhotoboothResult::Clear( void )
{GUCEF_TRACE;

    *this = CPhotoboothResult();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothResult::ClearFiles( void )
{GUCEF_TRACE;

    outputFolder.Clear();
    baseName.Clear();
    mainFile.Clear();
    sidecarFile.Clear();
    files.clear();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothResult::AddFile( const CORE::CString& name, UInt32 size )
{GUCEF_TRACE;

    SFile file;
    file.name = name;
    file.size = size;
    files.push_back( file );
}

void
CPhotoboothResult::Save( CORE::CDataNode& tree ) const
{GUCEF_TRACE;

    tree.SetNodeType( GUCEF_DATATYPE_OBJECT );
    tree.SetAttribute( "success", success );
    tree.SetAttribute( "reason", problem );
    if ( !success )
        return;
    tree.SetAttribute( "outputFolder", outputFolder );
    tree.SetAttribute( "baseName", baseName );
    tree.SetAttribute( "cookTarget", cookTarget );
    tree.SetAttribute( "renderer", renderer );
    tree.SetAttribute( "mainFile", mainFile );
    tree.SetAttribute( "sidecar", sidecarFile );
    CORE::CDataNode* list = tree.AddChild( "files", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<files.size(); ++i )
    {
        CORE::CDataNode* file = list->AddChild( "file", GUCEF_DATATYPE_OBJECT );
        file->SetAttribute( "name", files[ i ].name );
        file->SetAttribute( "size", files[ i ].size );
    }
    if ( !picture.IsNULL() )
    {
        tree.SetAttribute( "width", picture->GetWidthInPixels() );
        tree.SetAttribute( "height", picture->GetHeightInPixels() );
    }
    if ( hasPivot )
    {
        CORE::CDataNode* pivot = tree.AddChild( "pivot", GUCEF_DATATYPE_OBJECT );
        pivot->SetAttribute( "x", pivotX );
        pivot->SetAttribute( "y", pivotY );
    }
    CORE::CDataNode* bounds = tree.AddChild( "bounds", GUCEF_DATATYPE_OBJECT );
    bounds->SetAttribute( "x", boundsX );
    bounds->SetAttribute( "y", boundsY );
    bounds->SetAttribute( "width", boundsWidth );
    bounds->SetAttribute( "height", boundsHeight );
    CORE::CDataNode* statistics = tree.AddChild( "statistics", GUCEF_DATATYPE_OBJECT );
    statistics->SetAttribute( "tiles", this->tiles );
    statistics->SetAttribute( "renderTileSize", renderTileSize );
    statistics->SetAttribute( "matted", matted );
    statistics->SetAttribute( "renderMs", renderMs );
    statistics->SetAttribute( "processMs", processMs );
    statistics->SetAttribute( "glowPixels", glowPixels );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
