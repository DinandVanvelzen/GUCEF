/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#include "gucefVECTORGFX_CDrawingStyle.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDrawingStyle::CDrawingStyle( void )
    : base()      ,
      overrides()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDrawingStyle::~CDrawingStyle()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDrawingStyle::Resolve( const CDrawingParameters& parameters, SDrawingStyleSettings& settings ) const
{GUCEF_TRACE;

    settings = base;
    for ( size_t i=0; i<overrides.size(); ++i )
    {
        if ( overrides[ i ].when.Evaluate( parameters ) )
            settings.Apply( overrides[ i ].settings );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDrawingStyle::operator==( const CDrawingStyle& other ) const
{GUCEF_TRACE;

    return base == other.base && overrides == other.overrides;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingStyle::Write( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( !base.Write( node ) )
        return false;
    if ( overrides.empty() )
        return true;
    CORE::CDataNode* list = node.AddChild( "overrides" );
    if ( GUCEF_NULL == list )
        return false;
    for ( size_t i=0; i<overrides.size(); ++i )
    {
        CORE::CDataNode* child = list->AddChild( "override" );
        if ( GUCEF_NULL == child )
            return false;
        if ( !overrides[ i ].when.IsEmpty() )
        {
            CORE::CDataNode* when = child->AddChild( "when" );
            if ( GUCEF_NULL == when || !overrides[ i ].when.Write( *when ) )
                return false;
        }
        if ( !overrides[ i ].settings.Write( *child ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingStyle::Read( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CDrawingStyle read;
    if ( !read.base.Read( node ) )
        return false;
    const CORE::CDataNode* list = node.FindChild( "overrides" );
    for ( const CORE::CDataNode* child = GUCEF_NULL != list ? list->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != child; child = child->GetNext() )
    {
        SDrawingStyleOverride override;
        const CORE::CDataNode* when = child->FindChild( "when" );
        if ( GUCEF_NULL != when && !override.when.Read( *when ) )
            return false;
        if ( !override.settings.Read( *child ) )
            return false;
        read.overrides.push_back( override );
    }
    *this = read;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
