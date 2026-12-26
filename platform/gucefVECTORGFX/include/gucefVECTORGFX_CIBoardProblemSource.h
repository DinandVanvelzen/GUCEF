/*
 *  gucefVECTORGFX: tells the problems of a board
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

#ifndef GUCEF_VECTORGFX_CIBOARDPROBLEMSOURCE_H
#define GUCEF_VECTORGFX_CIBOARDPROBLEMSOURCE_H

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

#ifndef GUCEF_VECTORGFX_CBOARDPROBLEM_H
#include "gucefVECTORGFX_CBoardProblem.h"
#define GUCEF_VECTORGFX_CBOARDPROBLEM_H
#endif /* GUCEF_VECTORGFX_CBOARDPROBLEM_H ? */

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

/** tells the problems of a board */
class GUCEF_VECTORGFX_PUBLIC_CPP CIBoardProblemSource
{
    public:

    CIBoardProblemSource( void );

    virtual ~CIBoardProblemSource();

    /** Another value when the problems changed */
    virtual UInt64 GetProblemRevision( void ) const = 0;

    virtual void GetProblems( TBoardProblemVector& problems ) const = 0;

    private:

    CIBoardProblemSource( const CIBoardProblemSource& src );              /**< not implemented */
    CIBoardProblemSource& operator=( const CIBoardProblemSource& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CIBOARDPROBLEMSOURCE_H ? */
