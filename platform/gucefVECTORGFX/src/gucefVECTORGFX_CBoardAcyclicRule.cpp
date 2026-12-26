/*
 *  gucefVECTORGFX: the rule of a graph without cycles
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H
#include "gucefVECTORGFX_CBoardConnectionRequest.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#include "gucefVECTORGFX_CBoardGraphQuery.h"
#define GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#endif /* GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#include "gucefVECTORGFX_CBoardAcyclicRule.h"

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

CBoardAcyclicRule::CBoardAcyclicRule( void )
    : CIBoardConnectionRule()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardAcyclicRule::~CBoardAcyclicRule()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardConnectionAnswer
CBoardAcyclicRule::CheckConnection( const CBoardContext& context, const CBoardConnectionRequest& request ) const
{GUCEF_TRACE;

    const CSceneDocument* document = GUCEF_NULL != request.GetDocument() ? request.GetDocument() : context.GetDocument();
    if ( GUCEF_NULL != document && CBoardGraphQuery( *document ).WouldMakeCycle( request.GetSource().GetElementId(), request.GetTarget().GetElementId(), request.GetReplacedConnectorId() ) )
        return CBoardConnectionAnswer::Refuse( "cycle", "The connection would close a circle" );
    return CBoardConnectionAnswer();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
