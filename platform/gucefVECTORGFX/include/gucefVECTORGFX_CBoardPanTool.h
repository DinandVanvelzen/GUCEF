/*
 *  gucefVECTORGFX: moves the view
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

#ifndef GUCEF_VECTORGFX_CBOARDPANTOOL_H
#define GUCEF_VECTORGFX_CBOARDPANTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CIBOARDTOOL_H
#include "gucefVECTORGFX_CIBoardTool.h"
#define GUCEF_VECTORGFX_CIBOARDTOOL_H
#endif /* GUCEF_VECTORGFX_CIBOARDTOOL_H ? */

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

class CBoardController;
class CBoardInputEvent;

/*-------------------------------------------------------------------------*/

/** Moves the view with the pointer. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardPanTool : public CIBoardTool
{
    public:

    static const CORE::CString ToolId;

    CBoardPanTool( void );

    virtual ~CBoardPanTool() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetId( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnEvent( CBoardController& controller, const CBoardInputEvent& event ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsBusy( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool m_isDragging;
    Float64 m_x;
    Float64 m_y;

    CBoardPanTool( const CBoardPanTool& src );              /**< not implemented */
    CBoardPanTool& operator=( const CBoardPanTool& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDPANTOOL_H ? */
