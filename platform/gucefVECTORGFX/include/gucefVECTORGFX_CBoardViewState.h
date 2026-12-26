/*
 *  gucefVECTORGFX: what a view of a board remembers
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

#ifndef GUCEF_VECTORGFX_CBOARDVIEWSTATE_H
#define GUCEF_VECTORGFX_CBOARDVIEWSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEVIEWPORT_H
#include "gucefVECTORGFX_CSceneViewport.h"
#define GUCEF_VECTORGFX_CSCENEVIEWPORT_H
#endif /* GUCEF_VECTORGFX_CSCENEVIEWPORT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDSELECTION_H
#include "gucefVECTORGFX_CBoardSelection.h"
#define GUCEF_VECTORGFX_CBOARDSELECTION_H
#endif /* GUCEF_VECTORGFX_CBOARDSELECTION_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDFOLDING_H
#include "gucefVECTORGFX_CBoardFolding.h"
#define GUCEF_VECTORGFX_CBOARDFOLDING_H
#endif /* GUCEF_VECTORGFX_CBOARDFOLDING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CSceneDocument;

/*-------------------------------------------------------------------------*/

/**
 *  Viewport, selection and folding of a view. The application can read it, set it and store it; folded and selected
 *  elements are stored by their application key when they have one.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardViewState
{
    public:

    CBoardViewState( void );

    const CSceneViewport& GetViewport( void ) const { return m_viewport; }
    CSceneViewport& GetViewport( void ) { return m_viewport; }
    void SetViewport( const CSceneViewport& value ) { m_viewport = value; }

    const CBoardSelection& GetSelection( void ) const { return m_selection; }
    CBoardSelection& GetSelection( void ) { return m_selection; }
    void SetSelection( const CBoardSelection& value ) { m_selection = value; }

    const CBoardFolding& GetFolding( void ) const { return m_folding; }
    CBoardFolding& GetFolding( void ) { return m_folding; }
    void SetFolding( const CBoardFolding& value ) { m_folding = value; }

    bool Serialize( const CSceneDocument& document, CORE::CDataNode& node ) const;

    bool Deserialize( const CSceneDocument& document, const CORE::CDataNode& node );

    private:

    CSceneViewport m_viewport;
    CBoardSelection m_selection;
    CBoardFolding m_folding;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDVIEWSTATE_H ? */
