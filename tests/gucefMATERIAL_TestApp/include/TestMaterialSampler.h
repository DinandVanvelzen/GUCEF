/*
 *  gucefMATERIAL_TestApp: A texture sampler for the tests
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

#ifndef GUCEF_MATERIAL_TESTAPP_TESTMATERIALSAMPLER_H
#define GUCEF_MATERIAL_TESTAPP_TESTMATERIALSAMPLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Gives a colour that depends on the uv for the texture "Known", so the tests can see which uv a graph used; every
 *  other texture cannot be sampled.
 */
class CTestSampler : public GUCEF::MATERIAL::CMaterialGraphEvaluator::CITextureSampler
{
    public:

    virtual bool Sample( const GUCEF::CORE::CString& texture, const GUCEF::Float32* uvw, GUCEF::UInt32 dims, GUCEF::Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) dims;
        if ( "Known" != texture )
            return false;
        rgba[ 0 ] = uvw[ 0 ]; rgba[ 1 ] = uvw[ 1 ]; rgba[ 2 ] = 0.5f; rgba[ 3 ] = 1.0f;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_TESTAPP_TESTMATERIALSAMPLER_H ? */
