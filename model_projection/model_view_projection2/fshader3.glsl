#version 150

// Question: "In the fragment shader... Compute the required lighting vectors... Compute the ambient, diffuse, and (optionally) specular components"

in vec3 fN;
in vec3 fL;
in vec3 fE;

out vec4 fColour;

uniform vec4 uAmbientProduct, uDiffuseProduct, uSpecularProduct;
uniform float uShininess;
uniform int uLightType;          // 0: Point, 1: Directional, 2: Spotlight
uniform vec3 uSpotDir;           // Spotlight direction in eye coords
uniform float uSpotCosCutoff;    // cos(theta)
uniform float uSpotExponent;     // spotlight falloff

void main()
{
    // Question: "Compute the required lighting vectors"
    vec3 N = normalize(fN);
    vec3 E = normalize(fE);
    vec3 L = normalize(fL);

    // Question: "halfway or reflection vector depending on your chosen model" (Halfway vector H for Blinn-Phong)
    vec3 H = normalize( L + E );

    float spotlightFactor = 1.0;
    if(uLightType == 2) {
        // Question: "Spotlight" – attenuate light outside cone
        vec3 LtoP = normalize(-fL); // Vector from light to fragment
        float spotCos = dot(LtoP, normalize(uSpotDir));
        if(spotCos < uSpotCosCutoff) {
            spotlightFactor = 0.0;
        } else {
            spotlightFactor = pow(spotCos, uSpotExponent);
        }
    }

    // Question: "Compute the ambient, diffuse... components"
    vec4 ambient = uAmbientProduct;

    float Kd = max( dot(L, N), 0.0 );
    vec4 diffuse = Kd * uDiffuseProduct * spotlightFactor;

    // Question: "(optionally) specular components"
    float Ks = pow( max(dot(N, H), 0.0), uShininess );
    vec4 specular = Ks * uSpecularProduct * spotlightFactor;

    if( dot(L, N) < 0.0 ) {
	specular = vec4(0.0, 0.0, 0.0, 1.0);
    }

    // Question: "Combine these components to obtain the final fragment colour."
    fColour = ambient + diffuse + specular;
    fColour.a = 1.0;
}

