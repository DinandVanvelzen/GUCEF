/*
-----------------------------------------------------------------------------
This source file is part of OGRE
(Object-oriented Graphics Rendering Engine)
For the latest info, see http://www.ogre3d.org/

Copyright (c) 2000-2014 Torus Knot Software Ltd

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
-----------------------------------------------------------------------------
*/
#include "OgreShaderPrecompiledHeaders.h"
#include "OgreRenderTarget.h" // DV edit: the samples of the target
#ifdef RTSHADER_SYSTEM_BUILD_CORE_SHADERS

namespace Ogre {
	namespace RTShader {

		const String SRS_ALPHA_TEST = "FFP_Alpha_Test";


		//-----------------------------------------------------------------------
		const Ogre::String& FFPAlphaTest::getType() const
		{
			return SRS_ALPHA_TEST;
		}


		//-----------------------------------------------------------------------
		bool FFPAlphaTest::resolveParameters(ProgramSet* programSet)
		{
			Program* psProgram  = programSet->getCpuProgram(GPT_FRAGMENT_PROGRAM);
			Function* psMain = psProgram->getEntryPointFunction();

			mPSAlphaRef = psProgram->resolveParameter(GpuProgramParameters::ACT_SURFACE_ALPHA_REJECTION_VALUE);
			mPSAlphaFunc = psProgram->resolveParameter(GCT_FLOAT1, "gAlphaFunc");

			mPSOutDiffuse = psMain->resolveOutputParameter(Parameter::SPC_COLOR_DIFFUSE);

			// DV edit: the edge of the mask in the samples of the pixel
			if (mAlphaToCoverage)
				mPSHasSamples = psProgram->resolveParameter(GCT_FLOAT1, "gHasSamples");

			return true;
		}



		//-----------------------------------------------------------------------
		bool FFPAlphaTest::resolveDependencies(ProgramSet* programSet)
		{
			Program* psProgram = programSet->getCpuProgram(GPT_FRAGMENT_PROGRAM);
			psProgram->addDependency(FFP_LIB_ALPHA_TEST);
			return true;
		}

		//-----------------------------------------------------------------------

		void FFPAlphaTest::copyFrom( const SubRenderState& rhs )
		{

		}

		bool FFPAlphaTest::addFunctionInvocations( ProgramSet* programSet )
		{
			Program* psProgram = programSet->getCpuProgram(GPT_FRAGMENT_PROGRAM);
			Function* psMain = psProgram->getEntryPointFunction();

            // DV edit: the edge of the mask in the samples of the pixel
            if (mAlphaToCoverage)
            {
                psMain->getStage(FFP_PS_ALPHA_TEST)
                    .callFunction("FFP_Alpha_Coverage", {In(mPSAlphaFunc), In(mPSAlphaRef), In(mPSHasSamples), InOut(mPSOutDiffuse)});
                return true;
            }
            psMain->getStage(FFP_PS_ALPHA_TEST)
                .callFunction(FFP_FUNC_ALPHA_TEST, {In(mPSAlphaFunc), In(mPSAlphaRef), In(mPSOutDiffuse)});

            return true;
		}

		int FFPAlphaTest::getExecutionOrder() const
		{
			return FFP_ALPHA_TEST;
		}

		bool FFPAlphaTest::preAddToRenderState( const RenderState* renderState, Pass* srcPass, Pass* dstPass )
		{
			// DV edit: only the functions that keep the larger alpha have an edge to spread
			mAlphaToCoverage = srcPass->isAlphaToCoverageEnabled() &&
				(srcPass->getAlphaRejectFunction() == CMPF_GREATER || srcPass->getAlphaRejectFunction() == CMPF_GREATER_EQUAL);
			return srcPass->getAlphaRejectFunction() != CMPF_ALWAYS_PASS;
		}

		void FFPAlphaTest::updateGpuProgramsParams( Renderable* rend, const Pass* pass, const AutoParamDataSource* source, const LightList* pLightList )
		{
			mPSAlphaFunc->setGpuParameter((float)pass->getAlphaRejectFunction());
			// DV edit: without samples the mask is cut off as without alpha to coverage
			if (mPSHasSamples)
			{
				const RenderTarget* target = source->getCurrentRenderTarget();
				mPSHasSamples->setGpuParameter(target && target->getFSAA() > 1 ? 1.0f : 0.0f);
			}
		}

		//----------------------Factory Implementation---------------------------
		//-----------------------------------------------------------------------
		const String& FFPAlphaTestFactory ::getType() const
		{
			return SRS_ALPHA_TEST;
		}

		//-----------------------------------------------------------------------
		SubRenderState*	FFPAlphaTestFactory::createInstanceImpl()
		{
			return OGRE_NEW FFPAlphaTest;
		}
	}
}
#endif


