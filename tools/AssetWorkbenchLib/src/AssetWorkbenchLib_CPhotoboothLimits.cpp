/*
 *  AssetWorkbenchLib: the machine limits of the photobooth in the application configuration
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


#include "AssetWorkbenchLib_CPhotoboothLimits.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPhotoboothLimits::ConfigName = "photobooth";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
ReadLimit( const CORE::CDataNode& node, const char* name, UInt32& value )
{
    const UInt32 read = node.GetAttributeValueOrChildValueByName( name ).AsUInt32( value, true );
    if ( 0 != read )
        value = read;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothLimits::CPhotoboothLimits( void )
    : maxRenderTile( CPhotoboothSettings::DefaultMaxRenderTile )
    , maxOutputSide( CPhotoboothSettings::DefaultMaxOutputSide )
    , maxTilesInFlight( CPhotoboothJob::DefaultMaxTilesInFlight )
    , stitchBudgetMiB( CPhotoboothJob::DefaultStitchBudgetMiB )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPhotoboothLimits::Load( const CORE::CDataNode& section )
{GUCEF_TRACE;

    const CORE::CDataNode* node = section.FindChild( ConfigName );
    if ( GUCEF_NULL == node )
        return;
    ReadLimit( *node, "maxRenderTile", maxRenderTile );
    ReadLimit( *node, "maxOutputSide", maxOutputSide );
    ReadLimit( *node, "maxTilesInFlight", maxTilesInFlight );
    ReadLimit( *node, "stitchBudgetMiB", stitchBudgetMiB );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothLimits::Save( CORE::CDataNode& section ) const
{GUCEF_TRACE;

    section.DelChild( ConfigName );
    CORE::CDataNode* node = section.AddChild( ConfigName, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return;
    node->SetAttribute( "maxRenderTile", maxRenderTile );
    node->SetAttribute( "maxOutputSide", maxOutputSide );
    node->SetAttribute( "maxTilesInFlight", maxTilesInFlight );
    node->SetAttribute( "stitchBudgetMiB", stitchBudgetMiB );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothLimits::ApplyTo( CPhotoboothSettings& settings ) const
{GUCEF_TRACE;

    settings.maxRenderTile = maxRenderTile;
    settings.maxOutputSide = maxOutputSide;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothLimits::ApplyTo( CPhotoboothJob& job ) const
{GUCEF_TRACE;

    job.SetMaxTilesInFlight( maxTilesInFlight );
    job.SetStitchBudgetMiB( stitchBudgetMiB );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
