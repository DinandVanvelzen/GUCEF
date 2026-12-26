/*
 *  gucefVECTORGFX: a tool of a board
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

#ifndef GUCEF_VECTORGFX_CIBOARDTOOL_H
#define GUCEF_VECTORGFX_CIBOARDTOOL_H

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
class CSceneOperation;

/*-------------------------------------------------------------------------*/

/**
 *  Turns events into batches. A tool changes nothing itself: a gesture ends in one batch that it gives to the controller,
 *  and shows its state until then as a preview.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CIBoardTool
{
    public:

    CIBoardTool( void );

    virtual ~CIBoardTool();

    virtual CORE::CString GetId( void ) const = 0;

    /** Whether the tool used the event */
    virtual bool OnEvent( CBoardController& controller, const CBoardInputEvent& event ) = 0;

    virtual void OnActivate( CBoardController& controller );

    virtual void OnDeactivate( CBoardController& controller );

    /** Whether a gesture runs */
    virtual bool IsBusy( void ) const;

    /** The changes that the running gesture would make */
    virtual bool GetPreview( CSceneOperation& preview ) const;

    private:

    CIBoardTool( const CIBoardTool& src );              /**< not implemented */
    CIBoardTool& operator=( const CIBoardTool& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CIBOARDTOOL_H ? */
