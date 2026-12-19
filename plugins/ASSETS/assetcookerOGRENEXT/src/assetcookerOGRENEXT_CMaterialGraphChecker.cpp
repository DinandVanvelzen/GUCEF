/*
 *  assetcookerOGRENEXT: The material graphs that the PBS of pluginglueOGRENEXT draws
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

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H
#include "gucefMATERIAL_CMaterialGraphStagePlan.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H
#include "pluginglueOGRENEXT_CMaterialGraphPieceWriter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHFACTS_H
#include "assetcookerOGRENEXT_CMaterialGraphFacts.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHFACTS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHFACTS_H ? */

#include "assetcookerOGRENEXT_CMaterialGraphChecker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraphChecker::CMaterialGraphChecker( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphChecker::~CMaterialGraphChecker()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphChecker::CheckGraph( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const
{GUCEF_TRACE;

    bool hasSurface = false;
    for ( GUCEF::map< CORE::CString, Int32 >::const_iterator o = graph.outputs.begin(); o != graph.outputs.end() && !hasSurface; ++o )
        hasSurface = !MATERIAL::CMaterialGraph::IsVertexOutput( (*o).first );
    if ( !hasSurface )
    {
        problem = "it has vertex outputs only, and the PBS takes the whole surface from a graph";
        return false;
    }
    CMaterialGraphFacts facts;
    return facts.Build( graph, problem );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphChecker::CheckVertexStage( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphChecker::CheckPixelStage( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphChecker::CheckTerrainLayer( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const
{GUCEF_TRACE;

    MATERIAL::CMaterialGraphStagePlan plan;
    PLUGINGLUE::OGRENEXT::CMaterialGraphPieceWriter writer;
    return plan.Build( graph, problem ) && writer.WriteLayer( plan, problem );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphChecker::GetVertexTextures( const MATERIAL::CMaterialGraph& graph, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphChecker::CheckTextures( const MATERIAL::CMaterialGraph& graph, const CORE::CString::StringVector& available, CORE::CString& problem ) const
{GUCEF_TRACE;

    CMaterialGraphFacts facts;
    if ( !facts.Build( graph, problem ) )
        return false;
    CORE::CString missing;
    for ( size_t t=0; t<facts.GetTextureNames().size(); ++t )
        if ( std::find( available.begin(), available.end(), facts.GetTextureNames()[ t ] ) == available.end() )
            missing += ( missing.IsNULLOrEmpty() ? "" : ", " ) + facts.GetTextureNames()[ t ];
    if ( missing.IsNULLOrEmpty() )
        return true;
    problem = "it reads the texture " + missing + ", which is not there";
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
