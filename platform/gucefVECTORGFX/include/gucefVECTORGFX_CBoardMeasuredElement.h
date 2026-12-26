/*
 *  gucefVECTORGFX: the size of an element with the places of its parts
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

#ifndef GUCEF_VECTORGFX_CBOARDMEASUREDELEMENT_H
#define GUCEF_VECTORGFX_CBOARDMEASUREDELEMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENERECT_H
#include "gucefVECTORGFX_CSceneRect.h"
#define GUCEF_VECTORGFX_CSCENERECT_H
#endif /* GUCEF_VECTORGFX_CSCENERECT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDMEASUREDPART_H
#include "gucefVECTORGFX_CBoardMeasuredPart.h"
#define GUCEF_VECTORGFX_CBOARDMEASUREDPART_H
#endif /* GUCEF_VECTORGFX_CBOARDMEASUREDPART_H ? */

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

/** the size of an element with the places of its parts */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardMeasuredElement
{
    public:

    CBoardMeasuredElement( void );

    Float64 GetWidth( void ) const { return m_width; }
    void SetWidth( Float64 value ) { m_width = value; }

    Float64 GetHeight( void ) const { return m_height; }
    void SetHeight( Float64 value ) { m_height = value; }

    const CSceneRect& GetTitleRect( void ) const { return m_titleRect; }
    CSceneRect& GetTitleRect( void ) { return m_titleRect; }
    void SetTitleRect( const CSceneRect& value ) { m_titleRect = value; }

    const CSceneRect& GetTextRect( void ) const { return m_textRect; }
    CSceneRect& GetTextRect( void ) { return m_textRect; }
    void SetTextRect( const CSceneRect& value ) { m_textRect = value; }

    const TBoardMeasuredPartVector& GetPorts( void ) const { return m_ports; }
    TBoardMeasuredPartVector& GetPorts( void ) { return m_ports; }

    const TBoardMeasuredPartVector& GetAttachments( void ) const { return m_attachments; }
    TBoardMeasuredPartVector& GetAttachments( void ) { return m_attachments; }

    private:

    Float64 m_width;
    Float64 m_height;
    CSceneRect m_titleRect;
    CSceneRect m_textRect;
    TBoardMeasuredPartVector m_ports;
    TBoardMeasuredPartVector m_attachments;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDMEASUREDELEMENT_H ? */
