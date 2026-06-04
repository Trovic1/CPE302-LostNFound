"use client";

import type { CSSProperties, FormEvent } from "react";
import { useEffect, useState } from "react";

const WHATSAPP_NUMBER = "2348075810520";

const navigation = [
  { label: "Home", href: "#home" },
  { label: "About", href: "#about" },
  { label: "Menu", href: "#menu" },
  { label: "Events", href: "#events" },
  { label: "Gallery", href: "#gallery" },
  { label: "Reviews", href: "#testimonials" },
  { label: "Contact", href: "#contact" },
];

const highlights = [
  {
    title: "Fresh Daily",
    description: "Prepared with vibrant, hand-picked fruits and a clean finish.",
  },
  {
    title: "Events & Training",
    description: "Elaborate or mini events — plus training on our products.",
  },
  {
    title: "Open 24 Hours",
    description: "Easy ordering and fast follow-up on WhatsApp, anytime.",
  },
];

type MenuItem = {
  title: string;
  description: string;
  price: string;
  image: string;
  emoji: string;
};

const menuItems: MenuItem[] = [
  {
    title: "Fruit Parfaits",
    description:
      "Layered yogurt, fresh fruits, crunchy granola, nuts and coconut. Available in different sizes and flavors.",
    price: "From ₦2,500",
    image: "/images/parfaits.jpg",
    emoji: "🥤",
  },
  {
    title: "Fruit Cups",
    description:
      "Fresh-cut fruits served in convenient cups and pineapple boats. Perfect for on-the-go, gifts and party favors.",
    price: "Small ₦1,500 · Medium ₦2,000 · Large ₦3,000",
    image: "/images/hero.jpg",
    emoji: "🍇",
  },
  {
    title: "Fruit Skewers",
    description:
      "Colorful fruit skewers in cups and tall glasses — a fresh, playful grab-and-go serving that always stands out.",
    price: "Price on request",
    image: "/images/skewers.jpg",
    emoji: "🍢",
  },
  {
    title: "Fruit Platters",
    description:
      "Beautifully arranged platters and tiered displays for sharing, gifting and elegant event tables.",
    price: "From ₦5,000",
    image: "/images/hero.jpg",
    emoji: "🍉",
  },
  {
    title: "Fresh Juices & Smoothies",
    description:
      "Freshly blended natural juices served from elegant dispensers — a refreshing centerpiece for any event.",
    price: "Price on request",
    image: "/images/juices.jpg",
    emoji: "🧃",
  },
  {
    title: "Event Catering & Training",
    description:
      "Full fruit catering for weddings, birthdays and corporate events — plus hands-on training on our products.",
    price: "Custom quote",
    image: "/images/catering.jpg",
    emoji: "🎉",
  },
];

const eventTypes = [
  {
    icon: "💍",
    title: "Weddings",
    description: "Elegant fruit displays that feel polished, generous and memorable.",
  },
  {
    icon: "🎂",
    title: "Birthday Parties",
    description: "Colorful healthy treats for children, adults and themed celebrations.",
  },
  {
    icon: "🏢",
    title: "Corporate Events",
    description: "Professional fruit setups for meetings, launches, networking and gifting.",
  },
  {
    icon: "🎓",
    title: "Trainings",
    description: "Hands-on training on our parfaits, cups, platters and event styling.",
  },
];

type GalleryItem = {
  title: string;
  caption: string;
  image: string;
};

const galleryItems: GalleryItem[] = [
  {
    title: "Pineapple Boat Cups",
    caption: "Fresh-cut fruit served in pineapple halves on a tiered display.",
    image: "/images/hero.jpg",
  },
  {
    title: "Signature Parfaits",
    caption: "Layered yogurt, granola and fruit with a clean premium finish.",
    image: "/images/parfaits.jpg",
  },
  {
    title: "Fruit Skewer Tower",
    caption: "Tall glasses of colorful skewers styled for a standout table.",
    image: "/images/platters.jpg",
  },
  {
    title: "Parfait Cups",
    caption: "Individual cups with wooden spoons — easy and elegant to serve.",
    image: "/images/parfait-cups.jpg",
  },
  {
    title: "Fresh Juice Bar",
    caption: "Natural juices and smoothies served in cups and dispensers.",
    image: "/images/fruit-cups.jpg",
  },
  {
    title: "On The Day",
    caption: "Fresh fruit enjoyed by happy guests at events across Lagos.",
    image: "/images/team.jpg",
  },
];

const testimonials = [
  {
    quote:
      "The fruit platters at our wedding were absolutely stunning. Guests couldn't stop talking about how fresh and delicious everything was.",
    author: "Adebayo & Chioma",
  },
  {
    quote:
      "Ifiefruity catered my daughter's birthday party. The kids loved the colorful fruit cups and the presentation was perfect.",
    author: "Mrs. Okafor",
  },
  {
    quote:
      "Professional service and amazing quality. We use Ifiefruity for all our corporate events now.",
    author: "Tech Solutions Ltd",
  },
];

const contactItems = [
  {
    icon: "📍",
    label: "14 Olasepe Heritage, Denro Road, Ojodu Abiodun, Ojodu Berger, Lagos",
    href: "https://maps.google.com/?q=14+Olasepe+Heritage+Denro+Road+Ojodu+Abiodun+Ojodu+Berger+Lagos",
  },
  { icon: "🕐", label: "Open 24 hours", href: undefined },
  { icon: "📞", label: "0807 581 0520", href: "tel:08075810520" },
  {
    icon: "✉️",
    label: "ifienatural123@gmail.com",
    href: "mailto:ifienatural123@gmail.com",
  },
  {
    icon: "📱",
    label: "@Ifiefruity on Instagram",
    href: "https://instagram.com/Ifiefruity",
  },
  {
    icon: "📘",
    label: "Ifiefruity on Facebook",
    href: "https://www.facebook.com/Ifiefruity",
  },
  {
    icon: "💬",
    label: "Chat on WhatsApp",
    href: `https://wa.me/${WHATSAPP_NUMBER}`,
  },
];

function mediaStyle(image: string, overlay = "rgba(27, 77, 35, 0.06)"): CSSProperties {
  return {
    backgroundImage: `linear-gradient(${overlay}, ${overlay}), url('${image}')`,
  };
}

function galleryStyle(image: string): CSSProperties {
  return {
    backgroundImage: `linear-gradient(180deg, rgba(0,0,0,0.05), rgba(0,0,0,0.55)), url('${image}')`,
  };
}

export default function HomePage() {
  const [menuOpen, setMenuOpen] = useState(false);
  const [navScrolled, setNavScrolled] = useState(false);
  const [formNotice, setFormNotice] = useState("");

  useEffect(() => {
    const handleScroll = () => {
      setNavScrolled(window.scrollY > 12);
    };

    handleScroll();
    window.addEventListener("scroll", handleScroll, { passive: true });

    return () => window.removeEventListener("scroll", handleScroll);
  }, []);

  useEffect(() => {
    const revealElements = Array.from(
      document.querySelectorAll<HTMLElement>("[data-reveal]"),
    );

    if (window.matchMedia("(prefers-reduced-motion: reduce)").matches) {
      revealElements.forEach((element) => element.classList.add("in-view"));
      return;
    }

    const observer = new IntersectionObserver(
      (entries) => {
        entries.forEach((entry) => {
          if (entry.isIntersecting) {
            entry.target.classList.add("in-view");
            observer.unobserve(entry.target);
          }
        });
      },
      { threshold: 0.16 },
    );

    revealElements.forEach((element) => observer.observe(element));

    return () => observer.disconnect();
  }, []);

  const closeMenu = () => setMenuOpen(false);

  const handleSubmit = (event: FormEvent<HTMLFormElement>) => {
    event.preventDefault();

    const form = event.currentTarget;
    const formData = new FormData(form);
    const name = formData.get("name")?.toString().trim() ?? "";
    const email = formData.get("email")?.toString().trim() ?? "";
    const phone = formData.get("phone")?.toString().trim() ?? "";
    const message = formData.get("message")?.toString().trim() ?? "";

    const whatsappMessage = [
      `Hello! I'm ${name}.`,
      email ? `Email: ${email}.` : "",
      phone ? `Phone: ${phone}.` : "",
      `Message: ${message}`,
    ]
      .filter(Boolean)
      .join(" ");

    const whatsappUrl = `https://wa.me/${WHATSAPP_NUMBER}?text=${encodeURIComponent(whatsappMessage)}`;

    window.open(whatsappUrl, "_blank", "noopener,noreferrer");
    form.reset();
    setFormNotice("Opening WhatsApp so you can send your message.");
  };

  return (
    <>
      <nav className={`site-nav ${navScrolled ? "is-scrolled" : ""}`} id="mainNav">
        <div className="container nav-inner">
          <a className="logo" href="#home" onClick={closeMenu}>
            <img src="/images/logo.png" alt="Ifiefruity" className="logo-mark" />

            <span>Ifiefruity</span>
          </a>

          <div className="nav-actions">
            <button
              type="button"
              className="mobile-menu-toggle"
              aria-expanded={menuOpen}
              aria-controls="site-nav-links"
              aria-label="Toggle navigation menu"
              onClick={() => setMenuOpen((open) => !open)}
            >
              <span />
              <span />
              <span />
            </button>

            <ul
              className={`nav-links ${menuOpen ? "is-open" : ""}`}
              id="site-nav-links"
            >
              {navigation.map((item) => (
                <li key={item.href}>
                  <a href={item.href} onClick={closeMenu}>
                    {item.label}
                  </a>
                </li>
              ))}
              <li>
                <a href="#contact" className="nav-cta" onClick={closeMenu}>
                  Order Now
                </a>
              </li>
            </ul>
          </div>
        </div>
      </nav>

      <main>
        <section id="home" className="hero section-shell">
          <div className="container hero-grid">
            <div className="hero-copy reveal in-view">
              <div className="eyebrow">Fresh fruit creations across Lagos</div>
              <h1>
                Healthy fruit
                <span>beautifully served.</span>
              </h1>
              <p>
                From everyday fruit cups to event-ready platters, parfaits and fresh
                juices, Ifiefruity creates colorful, fresh and memorable fruit
                experiences — premium from the first glance to the last bite.
              </p>

              <div className="hero-actions">
                <a href="#contact" className="cta-button">
                  Order Now
                </a>
                <a href="#menu" className="secondary-button">
                  View Menu
                </a>
              </div>

              <div className="hero-highlights">
                {highlights.map((item) => (
                  <article className="highlight-card" key={item.title}>
                    <strong>{item.title}</strong>
                    <span>{item.description}</span>
                  </article>
                ))}
              </div>
            </div>

            <div className="hero-visual reveal in-view">
              <div className="hero-card">
                <div className="hero-image" style={mediaStyle("/images/hero.jpg")}>
                  <span className="hero-chip top">⭐ Crowd favorite</span>
                  <span className="hero-chip bottom">🎉 Event-ready setup</span>
                </div>
              </div>
            </div>
          </div>
        </section>

        <section id="about" className="section-shell reveal" data-reveal>
          <div className="container">
            <h2>About Us</h2>
            <p className="section-intro">
              We blend health, color and presentation into fruit experiences that feel
              thoughtful, celebratory and genuinely delicious.
            </p>

            <div className="about-card panel">
              <div className="about-media" style={mediaStyle("/images/founder.jpg")}>
                <span className="about-tag">Founder, Ifiefruity</span>
              </div>

              <div className="about-copy">
                <p>
                  Welcome to Ifiefruity, Lagos&apos; destination for fresh, delicious
                  fruit creations. We craft fruit parfaits, cups, skewers, platters and
                  fresh juices for intimate gatherings, grand celebrations and everyday
                  healthy cravings.
                </p>
                <p>
                  Based in Ojodu Berger, we cater to both elaborate and mini events
                  across Lagos, and also run trainings on our different products. Our
                  promise is simple: fresh ingredients, striking presentation and a
                  smooth experience from first message to final delivery.
                </p>

                <div className="about-pillars">
                  <article className="pillar">
                    <strong>Fresh ingredients</strong>
                    Fruits selected and prepared to stay crisp, juicy and appealing.
                  </article>
                  <article className="pillar">
                    <strong>Premium presentation</strong>
                    Every cup, platter and parfait styled to suit the occasion.
                  </article>
                  <article className="pillar">
                    <strong>Flexible &amp; trainable</strong>
                    Small cravings, full event catering and product training all covered.
                  </article>
                </div>
              </div>
            </div>
          </div>
        </section>

        <section id="menu" className="section-shell reveal" data-reveal>
          <div className="container">
            <div className="section-heading">
              <span className="section-tag">Our Products</span>
              <a href="#contact" className="inline-pill-link">
                Ask about availability
              </a>
            </div>
            <h2>Our Menu</h2>
            <p className="section-intro">
              Choose a quick personal order or plan a standout spread for your next
              event.
            </p>

            <div className="menu-grid">
              {menuItems.map((item) => {
                const orderUrl = `https://wa.me/${WHATSAPP_NUMBER}?text=${encodeURIComponent(
                  `Hi Ifiefruity! I'd like to order ${item.title}.`,
                )}`;

                return (
                  <article className="menu-item" key={item.title}>
                    <div className="menu-item-image" style={mediaStyle(item.image)}>
                      <span className="menu-item-emoji" aria-hidden="true">
                        {item.emoji}
                      </span>
                    </div>
                    <div className="menu-item-content">
                      <h3>{item.title}</h3>
                      <p>{item.description}</p>
                      <span className="price">{item.price}</span>
                      <a
                        className="order-link"
                        href={orderUrl}
                        target="_blank"
                        rel="noopener noreferrer"
                      >
                        Order on WhatsApp
                      </a>
                    </div>
                  </article>
                );
              })}
            </div>
          </div>
        </section>

        <section id="events" className="events section-shell reveal" data-reveal>
          <div className="container">
            <div className="events-shell panel">
              <h2>Events We Cover</h2>
              <p className="section-intro">
                Stylish fruit catering that fits intimate gatherings, family
                celebrations and polished brand events.
              </p>

              <div className="events-grid">
                {eventTypes.map((item) => (
                  <article className="event-card" key={item.title}>
                    <div className="event-icon" aria-hidden="true">
                      {item.icon}
                    </div>
                    <h3>{item.title}</h3>
                    <p>{item.description}</p>
                  </article>
                ))}
              </div>
            </div>
          </div>
        </section>

        <section id="gallery" className="section-shell reveal" data-reveal>
          <div className="container">
            <div className="section-heading">
              <span className="section-tag">Gallery</span>
              <a
                href="https://instagram.com/Ifiefruity"
                className="inline-pill-link"
                target="_blank"
                rel="noopener noreferrer"
              >
                More on Instagram
              </a>
            </div>
            <h2>Gallery</h2>
            <p className="section-intro">
              A taste of the bright, fresh and premium look your fruit setup can have.
            </p>

            <div className="gallery-grid">
              {galleryItems.map((item) => (
                <article
                  className="gallery-item"
                  key={item.title}
                  style={galleryStyle(item.image)}
                >
                  <strong>{item.title}</strong>
                  <span className="gallery-caption">{item.caption}</span>
                </article>
              ))}
            </div>
          </div>
        </section>

        <section id="testimonials" className="section-shell reveal" data-reveal>
          <div className="container">
            <div className="testimonials-shell panel">
              <h2>What Our Customers Say</h2>
              <p className="section-intro">
                Kind words from people who wanted freshness, quality and presentation
                all in one order.
              </p>

              <div className="testimonials-grid">
                {testimonials.map((item) => (
                  <article className="testimonial-card" key={item.author}>
                    <p className="testimonial-text">“{item.quote}”</p>
                    <p className="testimonial-author">— {item.author}</p>
                  </article>
                ))}
              </div>
            </div>
          </div>
        </section>

        <section id="contact" className="section-shell reveal" data-reveal>
          <div className="container">
            <div className="contact-shell panel">
              <h2>Get In Touch</h2>
              <p className="section-intro">
                Ready to order or plan an event? Send a message and continue the
                conversation on WhatsApp.
              </p>

              <div className="contact-container">
                <div className="contact-info-card">
                  <h3>Contact Information</h3>
                  <p className="contact-copy">
                    Reach out for quick orders, custom event requests, trainings or
                    collaborations.
                  </p>

                  <div className="contact-info">
                    {contactItems.map((item) => (
                      <div className="contact-item" key={item.label}>
                        <span className="contact-icon" aria-hidden="true">
                          {item.icon}
                        </span>
                        {item.href ? (
                          <a
                            href={item.href}
                            target={
                              item.href.startsWith("http") ? "_blank" : undefined
                            }
                            rel={
                              item.href.startsWith("http")
                                ? "noopener noreferrer"
                                : undefined
                            }
                          >
                            {item.label}
                          </a>
                        ) : (
                          <span>{item.label}</span>
                        )}
                      </div>
                    ))}
                  </div>
                </div>

                <div className="contact-form">
                  <h3>Send Us a Message</h3>
                  <form onSubmit={handleSubmit}>
                    <div className="form-group">
                      <label htmlFor="name">Name</label>
                      <input type="text" id="name" name="name" required />
                    </div>
                    <div className="form-group">
                      <label htmlFor="email">Email</label>
                      <input type="email" id="email" name="email" required />
                    </div>
                    <div className="form-group">
                      <label htmlFor="phone">Phone</label>
                      <input type="tel" id="phone" name="phone" />
                    </div>
                    <div className="form-group">
                      <label htmlFor="message">Message</label>
                      <textarea id="message" name="message" rows={5} required />
                    </div>
                    <button type="submit" className="submit-btn">
                      Send Message
                    </button>
                    <p className="form-notice" aria-live="polite">
                      {formNotice}
                    </p>
                  </form>
                </div>
              </div>
            </div>
          </div>
        </section>
      </main>

      <footer className="site-footer">
        <div className="container">
          <div className="footer-pill">
            © 2026 Ifiefruity. All rights reserved. Eat Healthy, Live Healthy. 🍓
          </div>
        </div>
      </footer>
    </>
  );
}
