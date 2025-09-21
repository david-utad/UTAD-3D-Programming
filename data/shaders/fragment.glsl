#version 330
#define MAX_LIGHTS 10
uniform sampler2D sDiffuse;
uniform int iUseTexture;
uniform sampler2D sDepth;
uniform int iUseShadows;
uniform vec3 vAmbient;
uniform int lLightSize;
struct Material
{
	vec4 vDiffuseColor;
	int iShininess;
};
struct Light
{
	vec4 vPos;
	vec3 vColor;
	float fLinearAtt;
	float fConstantAtt;
	float fQuadraticAtt;
};
uniform Light lLight[MAX_LIGHTS];
uniform Material oMaterial;

in vec3 vFPos;
in vec3 vFDepthCoord;
in vec3 vFColor;
in vec2 vFTex;
in vec3 vFNormal;

out vec4 vFragColor;

void main() {
	if (lLightSize > 0)
	{
		vec3 vDiffuse = vAmbient;
		vec3 vSpecular = vec3(0.0, 0.0, 0.0);
		vec3 vN = normalize(vFNormal);
		vec3 vL = vec3(0.0, 0.0, 0.0);
		float fAtt = 1.0;
		float fDot = 0.0;
		for(int iIndex = 0; iIndex < lLightSize; ++iIndex)
		{
			vL = -lLight[iIndex].vPos.xyz;
			fAtt = 1.0;
			if (lLight[iIndex].vPos.w == 1.0)
			{
				vL = lLight[iIndex].vPos.xyz - vFPos;
				fAtt = 1.0 / (lLight[iIndex].fConstantAtt + lLight[iIndex].fLinearAtt * length(vL) + lLight[iIndex].fQuadraticAtt * (length(vL) * length(vL)));
			}
			vL = normalize(vL);
			fDot = max(dot(vN, vL), 0.0);
			vDiffuse += (lLight[iIndex].vColor.xyz * fDot * fAtt);
			if ((oMaterial.iShininess > 0) && (fDot > 0.0))
			{
				vec3 vH = normalize(vL - normalize(vFPos));
				vSpecular += (lLight[iIndex].vColor.xyz * pow(max(dot(vN, vH), 0.0), oMaterial.iShininess) * fAtt);
			}
		}
		vDiffuse *= oMaterial.vDiffuseColor.xyz;
		vSpecular *= oMaterial.vDiffuseColor.xyz;
		float fAlpha = oMaterial.vDiffuseColor.w;
		if (iUseTexture != 0)
		{
			vec4 vTexture = texture(sDiffuse, vFTex);
			vDiffuse *= vec3(vTexture);
			vSpecular *= vec3(vTexture);
			fAlpha *= vTexture.w;
		}
		vFragColor = vec4(vDiffuse + vSpecular, fAlpha);
	}
	else
	{
		vFragColor = oMaterial.vDiffuseColor;
		if (iUseTexture != 0)
		{
			vFragColor *= texture(sDiffuse, vFTex);
		}
	}

	if (iUseShadows != 0)
	{
		vec4 vShadowColor = vec4(1.0, 1.0, 1.0, 1.0);
		if (texture2D(sDepth, vFDepthCoord.xy).z < (vFDepthCoord.z - 0.0009))
		{
			vShadowColor = vec4(vAmbient, 1.0);
		}
		vFragColor *= vShadowColor;
	}
}
