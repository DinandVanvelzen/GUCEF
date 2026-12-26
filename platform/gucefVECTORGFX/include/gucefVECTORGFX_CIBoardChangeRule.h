/*
 *  gucefVECTORGFX: decides about the changes of a board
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

#ifndef GUCEF_VECTORGFX_CIBOARDCHANGERULE_H
#define GUCEF_VECTORGFX_CIBOARDCHANGERULE_H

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

class CBoardChangeAnswer;
class CBoardContext;
class CSceneOperation;

/*-------------------------------------------------------------------------*/

/**
 *  Is asked for every batch that a gesture, a menu, a paste or a script proposes. Operations that the application sends
 *  itself (CBoardController::ApplyFromApplication()) are not put to it.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CIBoardChangeRule
{
    public:

    CIBoardChangeRule( void );

    virtual ~CIBoardChangeRule();

    virtual void CheckChange( const CBoardContext& context, const CSceneOperation& batch, CBoardChangeAnswer& answer ) = 0;

    private:

    CIBoardChangeRule( const CIBoardChangeRule& src );              /**< not implemented */
    CIBoardChangeRule& operator=( const CIBoardChangeRule& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CIBOARDCHANGERULE_H ? */
