/*
 *  gucefVECTORGFX: the rules that hold for every connection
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

#ifndef GUCEF_VECTORGFX_CBOARDBUILTINCONNECTIONRULE_H
#define GUCEF_VECTORGFX_CBOARDBUILTINCONNECTIONRULE_H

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

#ifndef GUCEF_VECTORGFX_CIBOARDCONNECTIONRULE_H
#include "gucefVECTORGFX_CIBoardConnectionRule.h"
#define GUCEF_VECTORGFX_CIBOARDCONNECTIONRULE_H
#endif /* GUCEF_VECTORGFX_CIBOARDCONNECTIONRULE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTIONANSWER_H
#include "gucefVECTORGFX_CBoardConnectionAnswer.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTIONANSWER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTIONANSWER_H ? */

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

class CBoardConnectionRequest;
class CBoardContext;

/*-------------------------------------------------------------------------*/

/** Output to input, types that fit, capacity of the ports, no connection to the same node. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardBuiltInConnectionRule : public CIBoardConnectionRule
{
    public:

    CBoardBuiltInConnectionRule( void );

    virtual ~CBoardBuiltInConnectionRule() GUCEF_VIRTUAL_OVERRIDE;

    virtual CBoardConnectionAnswer CheckConnection( const CBoardContext& context, const CBoardConnectionRequest& request ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CBoardBuiltInConnectionRule( const CBoardBuiltInConnectionRule& src );              /**< not implemented */
    CBoardBuiltInConnectionRule& operator=( const CBoardBuiltInConnectionRule& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDBUILTINCONNECTIONRULE_H ? */
