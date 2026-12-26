/*
 *  gucefVECTORGFX: a source of live states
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

#ifndef GUCEF_VECTORGFX_CIBOARDSTATESOURCE_H
#define GUCEF_VECTORGFX_CIBOARDSTATESOURCE_H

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

#ifndef GUCEF_VECTORGFX_CBOARDELEMENTSTATE_H
#include "gucefVECTORGFX_CBoardElementState.h"
#define GUCEF_VECTORGFX_CBOARDELEMENTSTATE_H
#endif /* GUCEF_VECTORGFX_CBOARDELEMENTSTATE_H ? */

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

/** A running system, a remote one or a recording that reports states. Poll() is called once per frame on the thread of the view. */
class GUCEF_VECTORGFX_PUBLIC_CPP CIBoardStateSource
{
    public:

    CIBoardStateSource( void );

    virtual ~CIBoardStateSource();

    /** The states that changed since the last call; false when there are none */
    virtual bool Poll( TBoardElementStateVector& changes ) = 0;

    private:

    CIBoardStateSource( const CIBoardStateSource& src );              /**< not implemented */
    CIBoardStateSource& operator=( const CIBoardStateSource& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CIBOARDSTATESOURCE_H ? */
