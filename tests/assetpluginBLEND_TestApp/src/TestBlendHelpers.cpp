/*
 *  assetpluginBLEND_TestApp: Test application for the Blender file plugin of the asset converter (assetpluginBLEND)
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

#include "TestBlendHelpers.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
FinishScene( CTestBlendBuilder& builder, const TAddressVector& objects, CORE::CDynamicBuffer& bytes, Float32 scaleLength )
{GUCEF_TRACE;

    TAddressVector none, children, top;
    const UInt64 collection = builder.AddCollection( "Collection", objects, none );
    children.push_back( collection );
    const UInt64 master = builder.AddCollection( "Master", none, children );
    top.push_back( builder.AddLayerCollection( collection, 0, none ) );
    builder.AddScene( "Scene", master, top, scaleLength );
    builder.Write( bytes );
}

/*-------------------------------------------------------------------------*/

bool
WriteAndImport( const CORE::CString& folder, const CORE::CDynamicBuffer& bytes, CAssetScene& scene, CConversionReport& report, const CORE::CString& file )
{GUCEF_TRACE;

    return WriteWorkFile( folder + "/" + file, bytes.GetConstBufferPtr(), bytes.GetDataSize() ) && ImportBlendFile( "work/" + folder, file, scene, report );
}

/*-------------------------------------------------------------------------*/

Int32
MaterialOfNode( const CAssetScene& scene, Int32 node )
{GUCEF_TRACE;

    if ( node < 0 || scene.nodes[ (size_t) node ].mesh < 0 )
        return -2;
    return scene.meshes[ (size_t) scene.nodes[ (size_t) node ].mesh ].subMeshes[ 0 ].materialIndex;
}

/*-------------------------------------------------------------------------*/

bool
ReportHasItem( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{GUCEF_TRACE;

    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
        {
            const CConversionReportItem& item = entries[ e ].items[ i ];
            if ( item.kind == kind && ( item.message.HasSubstr( text ) >= 0 || item.subject.HasSubstr( text ) >= 0 ) )
                return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/
