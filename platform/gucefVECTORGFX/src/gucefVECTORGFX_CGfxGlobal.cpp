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

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_MATH_CMATHGLOBAL_H
#include "gucefMATH_CMathGlobal.h"
#define GUCEF_MATH_CMATHGLOBAL_H
#endif /* GUCEF_MATH_CMATHGLOBAL_H ? */

#ifndef GUCEF_GEOMETRY_CGEOMETRYGLOBAL_H
#include "gucefGEOMETRY_CGeometryGlobal.h"
#define GUCEF_GEOMETRY_CGEOMETRYGLOBAL_H
#endif /* GUCEF_GEOMETRY_CGEOMETRYGLOBAL_H ? */

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#include "gucefVECTORGFX_CGlyphOutlineRegistry.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDNODEKINDREGISTRY_H
#include "gucefVECTORGFX_CFieldNodeKindRegistry.h"
#define GUCEF_VECTORGFX_CFIELDNODEKINDREGISTRY_H
#endif /* GUCEF_VECTORGFX_CFIELDNODEKINDREGISTRY_H ? */

#include "gucefVECTORGFX_CGfxGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static CGfxGlobal* g_instance = GUCEF_NULL;
static MT::CMutex g_instanceLock;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGfxGlobal*
CGfxGlobal::Instance( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_instanceLock );
    if ( GUCEF_NULL == g_instance )
    {
        // the modules this one builds on come first
        CORE::CCoreGlobal::Instance();
        MATH::CMathGlobal::Instance();
        GEOMETRY::CGeometryGlobal::Instance();
        IMAGE::CImageGlobal::Instance();
        g_instance = new CGfxGlobal();
    }
    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
CGfxGlobal::Deinstance( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_instanceLock );
    delete g_instance;
    g_instance = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CGfxGlobal::CGfxGlobal( void )
    : m_glyphOutlineRegistry( GUCEF_NULL )
    , m_fieldNodeKindRegistry( GUCEF_NULL )
{GUCEF_TRACE;

    m_glyphOutlineRegistry = GUCEF_NEW CGlyphOutlineRegistry();
    m_fieldNodeKindRegistry = GUCEF_NEW CFieldNodeKindRegistry();

}

/*-------------------------------------------------------------------------*/

CGfxGlobal::~CGfxGlobal()
{GUCEF_TRACE;

    GUCEF_DELETE m_fieldNodeKindRegistry;
    m_fieldNodeKindRegistry = GUCEF_NULL;
    GUCEF_DELETE m_glyphOutlineRegistry;
    m_glyphOutlineRegistry = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CGlyphOutlineRegistry&
CGfxGlobal::GetGlyphOutlineRegistry( void )
{GUCEF_TRACE;

    return *m_glyphOutlineRegistry;
}


/*-------------------------------------------------------------------------*/

CFieldNodeKindRegistry&
CGfxGlobal::GetFieldNodeKindRegistry( void )
{GUCEF_TRACE;

    return *m_fieldNodeKindRegistry;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
