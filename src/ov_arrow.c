/* Two points keep a straight arrow. A bent arrow stores P0, C1, C2, P3
 * in the same owned point array used by move, cancel and undo. */
#include "ov_style.h"
#include <math.h>

static POINT control(const OvAnno *a, int i)
{
    if (a->npt == 4) return a->pt[i];
    POINT start = a->pt[0], end = a->pt[a->npt - 1];
    return (POINT){start.x + (end.x - start.x) * i / 3,
                   start.y + (end.y - start.y) * i / 3};
}

int ov_arrow_handles(POINT *handles, int *codes, const OvAnno *a)
{
    handles[0] = a->pt[0];
    handles[1] = a->pt[a->npt - 1];
    handles[2] = control(a, 1);
    handles[3] = control(a, 2);
    codes[0] = END_A;
    codes[1] = END_B;
    codes[2] = CTRL_A;
    codes[3] = CTRL_B;
    return 4;
}

void ov_arrow_bend(OvAnno *a, const OvAnno *orig, int code, POINT delta)
{
    if (orig->npt == 2 && !delta.x && !delta.y) {
        a->pt[1] = orig->pt[1];
        a->npt = 2;
        return;
    }
    if (a->cap < 4) {
        POINT *pt = mem_grow(a->pt, 4 * sizeof *pt);
        if (!pt) return;
        a->pt = pt;
        a->cap = 4;
    }
    a->pt[3] = orig->pt[orig->npt - 1];
    a->pt[1] = control(orig, 1);
    a->pt[2] = control(orig, 2);
    int i = code == CTRL_A ? 1 : 2;
    a->pt[i].x += delta.x;
    a->pt[i].y += delta.y;
    a->npt = 4;
}

typedef struct { float x, y; } Vec;
typedef struct {
    Vec p[4];
    int steps;
    Vec base;
    int base_step; /* base is on the segment ending at this sample */
    float head[6];
} ArrowPath;

static Vec lerp(Vec a, Vec b, float t)
{
    return (Vec){a.x + t * (b.x - a.x), a.y + t * (b.y - a.y)};
}

static Vec sample(const ArrowPath *path, int i)
{
    const Vec *p = path->p;
    if (!i) return p[0];
    if (i == path->steps) return p[3];
    float t = (float)i / path->steps, u = 1.f - t;
    float a = u*u*u, b = 3*u*u*t, c = 3*u*t*t, d = t*t*t;
    return (Vec){a*p[0].x + b*p[1].x + c*p[2].x + d*p[3].x,
                 a*p[0].y + b*p[1].y + c*p[2].y + d*p[3].y};
}

static float distance2(Vec a, Vec b)
{
    float x = b.x - a.x, y = b.y - a.y;
    return x*x + y*y;
}

static bool arrow_path(ArrowPath *path, const OvAnno *a)
{
    Vec *p = path->p;
    for (int i = 0; i < a->npt; ++i)
        p[i] = (Vec){a->pt[i].x + .5f, a->pt[i].y + .5f};
    path->steps = 1;
    if (a->npt != 4) {
        p[3] = p[a->npt - 1];
    } else {
        /* Linear interpolation error <= max |B''| / (8 * steps^2).
         * The L1 norm bounds both endpoint second derivatives and their blend. */
        float bend = 0.f;
        for (int i = 0; i < 2; ++i) {
            float k = fabsf(p[i].x - 2*p[i+1].x + p[i+2].x)
                    + fabsf(p[i].y - 2*p[i+1].y + p[i+2].y);
            bend = MAXI(bend, k);
        }
        path->steps += (int)sqrtf(3.f * bend); /* at most 1/4 pixel error */
    }

    /* Find the rear corners of the head on a normal to the final chord.
     * Bound its length on very short arrows, including curves that loop back. */
    Vec tip = p[3];
    float head = 3.f * a->size + 8.f, reach2 = 0.f;
    for (int i = path->steps - 1; i >= 0; --i) {
        float d2 = distance2(tip, sample(path, i));
        reach2 = MAXI(reach2, d2);
        if (reach2 * .49f >= head * head) break;
    }
    if (reach2 < 1.f) return false;
    float short_head = .7f * sqrtf(reach2);
    head = MINI(head, short_head);
    Vec inner = tip;
    for (int i = path->steps; i > 0; --i) {
        Vec outer = sample(path, i - 1);
        if (distance2(tip, outer) >= head * head) {
            /* Intersect inner..outer with the circle around the tip. */
            float dx = outer.x - inner.x, dy = outer.y - inner.y;
            float x = inner.x - tip.x, y = inner.y - tip.y;
            float dot = dx*x + dy*y, len2 = dx*dx + dy*dy;
            float disc = dot*dot + len2 * (head*head - x*x - y*y);
            float t = (sqrtf(MAXI(0.f, disc)) - dot) / len2;
            Vec base = lerp(inner, outer, t);
            path->base = base;
            path->base_step = i;
            float nx = (tip.y - base.y) * .5f, ny = (base.x - tip.x) * .5f;
            path->head[0] = tip.x;       path->head[1] = tip.y;
            path->head[2] = base.x + nx; path->head[3] = base.y + ny;
            path->head[4] = base.x - nx; path->head[5] = base.y - ny;
            return true;
        }
        inner = outer;
    }
    return false;
}

void ov_arrow_draw(const OvAnno *a, const Surf *s)
{
    if (a->npt != 4 && !a->dashed) {
        POINT from = a->pt[0], to = a->pt[a->npt - 1];
        d_arrow(s, from.x + .5f, from.y + .5f, to.x + .5f, to.y + .5f, a->size, a->color);
        return;
    }
    ArrowPath path;
    if (!arrow_path(&path, a)) return;
    Vec from = path.p[0];
    float dash = MAXI(5.f, 3.f * a->size), gap = MAXI(4.f, 2.f * a->size);
    bool ink = true;
    float left = dash;
    for (int i = 1; i <= path.base_step; ++i) {
        Vec to = i == path.base_step ? path.base : sample(&path, i);
        if (!a->dashed) {
            d_line(s, from.x, from.y, to.x, to.y, a->size, a->color, 255);
        } else {
            float len = sqrtf(distance2(from, to));
            for (float at = 0.f; at < len;) {
                float advance = MINI(left, len - at);
                if (ink) {
                    Vec start = lerp(from, to, at / len);
                    Vec end = lerp(from, to, (at + advance) / len);
                    d_line(s, start.x, start.y, end.x, end.y, a->size, a->color, 255);
                }
                at += advance;
                left -= advance;
                if (left <= 0.f) {
                    ink = !ink;
                    left = ink ? dash : gap;
                }
            }
        }
        from = to;
    }
    d_convex(s, path.head, 3, a->color, 255);
}

static float segment_distance2(Vec p, Vec a, Vec b)
{
    float dx = b.x - a.x, dy = b.y - a.y, len2 = dx*dx + dy*dy;
    float t = len2 ? ((p.x - a.x)*dx + (p.y - a.y)*dy) / len2 : 0.f;
    return distance2(p, lerp(a, b, CLAMPI(t, 0.f, 1.f)));
}

bool ov_arrow_hit(const OvAnno *a, POINT point, int margin)
{
    float pad = 3.f * a->size + 12.f + margin;
    RECT bounds = {a->pt[0].x, a->pt[0].y, a->pt[0].x, a->pt[0].y};
    for (int i = 1; i < a->npt; ++i) {
        bounds.left = MINI(bounds.left, a->pt[i].x);
        bounds.top = MINI(bounds.top, a->pt[i].y);
        bounds.right = MAXI(bounds.right, a->pt[i].x);
        bounds.bottom = MAXI(bounds.bottom, a->pt[i].y);
    }
    if (point.x < bounds.left-pad || point.x > bounds.right+pad ||
        point.y < bounds.top-pad || point.y > bounds.bottom+pad) return false;

    ArrowPath path;
    if (!arrow_path(&path, a)) return false;
    Vec p = {point.x + .5f, point.y + .5f}, from = path.p[0];
    float tol = margin + .5f * a->size + .5f;
    for (int i = 1; i <= path.base_step; ++i) {
        Vec to = i == path.base_step ? path.base : sample(&path, i);
        if (segment_distance2(p, from, to) <= tol*tol) return true;
        from = to;
    }
    /* Triangle interior and the same picking margin around its edges. */
    bool inside = true;
    for (int i = 0; i < 3; ++i) {
        int j = (i + 1) % 3;
        Vec u = {path.head[2*i], path.head[2*i+1]}, v = {path.head[2*j], path.head[2*j+1]};
        if (segment_distance2(p, u, v) <= (float)margin*margin) return true;
        if ((v.x-u.x)*(p.y-u.y) - (v.y-u.y)*(p.x-u.x) > 0.f) inside = false;
    }
    return inside;
}
